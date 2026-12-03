/*-------------------------------------------------------------------------*
 * File:  HDART.C
 *-------------------------------------------------------------------------*/
/**
 * Optional enlarged pictures; see HDART.H.  The index is read the first
 * time it is wanted and each picture when first drawn, outside the game's own
 * memory manager.  They are kept in memory once read.
 *
 *<!-----------------------------------------------------------------------*/
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "HDART.H"

#define HD_FILENAME     "HDART.DAT"
#define HD_NAME_SIZE    32
#define HD_HEADER_SIZE  12
#define HD_RECORD_SIZE  48
#define HD_SLOTS        65536       /* a power of two */
#define HD_MOST_ADDED   2000        /* copies that are not in the file */

typedef struct T_hdEntry {
    char name[HD_NAME_SIZE+1] ;
    T_word16 a, b ;
    T_word32 offset ;               /* of its block in the file */
    T_word32 tableSize ;            /* 0 for textures */
    T_word32 colorSize ;
    T_byte8 *p_block ;              /* NULL until drawn */
    E_Boolean failed ;
    struct T_hdEntry *p_icon ;      /* if not from the file, its icon */
    T_hdTexture texture ;
} T_hdEntry ;

typedef struct {
    const T_void *p_picture ;
    T_hdEntry *p_entry ;            /* NULL: this picture has no copies */
} T_hdSlot ;

static E_Boolean G_enabled = FALSE ;
static E_Boolean G_loaded = FALSE ;
static FILE *G_file = NULL ;
/* The textures in memory, ordered by where their blocks are. */
static T_hdEntry **G_loadedEntries = NULL ;
static T_word32 G_numLoaded = 0 ;
static T_hdEntry *G_entries = NULL ;
/* The backdrop filled from a sky, and the detail of its pixels. */
static const T_byte8 *G_skyColors = NULL ;
static T_byte8 *G_skyDetail = NULL ;
static T_word32 G_skySize = 0 ;
static T_word32 G_numEntries = 0 ;
static T_hdEntry G_added[HD_MOST_ADDED] ;
static T_word32 G_numAdded = 0 ;
/* Which entry belongs to which picture in memory. */
static T_hdSlot G_slots[HD_SLOTS] ;
static T_word32 G_usedSlots = 0 ;

static T_word32 IRead(const T_byte8 *p, int bytes)
{
    T_word32 value = 0 ;
    int i ;

    for (i=bytes-1; i>=0; i--)
        value = (value << 8) | p[i] ;
    return value ;
}

static T_void ILoad(T_void)
{
    T_byte8 header[HD_HEADER_SIZE] ;
    T_byte8 record[HD_RECORD_SIZE] ;
    T_word32 count, i ;

    if (G_loaded)
        return ;
    G_loaded = TRUE ;

    G_file = fopen(HD_FILENAME, "rb") ;
    if (G_file == NULL)
        return ;
    if ((fread(header, 1, sizeof(header), G_file) != sizeof(header)) ||
            (memcmp(header, "AAHD6", 6) != 0))
        return ;
    count = IRead(header+8, 4) ;
    if ((count == 0) || (count > 0xFFFF))
        return ;
    G_entries = calloc(count, sizeof(T_hdEntry)) ;
    G_loadedEntries = calloc(count + HD_MOST_ADDED, sizeof(T_hdEntry *)) ;
    if ((G_entries == NULL) || (G_loadedEntries == NULL))
        return ;

    for (i=0; i<count; i++)  {
        T_hdEntry *p_entry = G_entries + i ;

        if (fread(record, 1, sizeof(record), G_file) != sizeof(record))
            return ;
        memcpy(p_entry->name, record, HD_NAME_SIZE) ;
        p_entry->a = (T_word16)IRead(record+32, 2) ;
        p_entry->b = (T_word16)IRead(record+34, 2) ;
        p_entry->offset = IRead(record+36, 4) ;
        p_entry->tableSize = IRead(record+40, 4) ;
        p_entry->colorSize = IRead(record+44, 4) ;
    }
    G_numEntries = count ;
}

/* Sets up the copies held in a block and files it by its address. */
static T_void IPlace(T_hdEntry *p_entry, T_byte8 *p_block)
{
    T_word32 area, at ;

    p_entry->p_block = p_block ;
    p_entry->texture.p_pixels[1] = p_block + p_entry->tableSize ;
    p_entry->texture.p_pixels[2] = p_entry->texture.p_pixels[1] ;
    area = (T_word32)p_entry->a * p_entry->b ;
    if (p_entry->tableSize == 0)  {
        p_entry->texture.p_pixels[2] += 4*area ;
    } else {
        p_entry->texture.p_columns[1] = (const T_hdColumn *)p_block ;
        p_entry->texture.p_columns[2] =
                p_entry->texture.p_columns[1] + 2*p_entry->b ;
    }

    for (at=G_numLoaded; (at > 0) &&
            ((uintptr_t)G_loadedEntries[at-1]->p_block > (uintptr_t)p_block);
            at--)
        G_loadedEntries[at] = G_loadedEntries[at-1] ;
    G_loadedEntries[at] = p_entry ;
    G_numLoaded++ ;
}

/* Reads a picture's block, if it is not in memory yet. */
static E_Boolean IFetch(T_hdEntry *p_entry)
{
    T_word32 size ;
    T_byte8 *p_block ;

    if (p_entry->p_block != NULL)
        return TRUE ;
    if (p_entry->failed)
        return FALSE ;

    size = p_entry->tableSize + 4*p_entry->colorSize ;
    if ((strncmp(p_entry->name, "OBJS/", 5) == 0) ||
            (strncmp(p_entry->name, "ICON/", 5) == 0))  {
        p_entry->texture.cover = 4*p_entry->colorSize ;
        size += p_entry->colorSize ;
    }
    p_block = malloc(size) ;
    if ((p_block == NULL) ||
            (fseek(G_file, (long)p_entry->offset, SEEK_SET) != 0) ||
            (fread(p_block, 1, size, G_file) != size))  {
        free(p_block) ;
        p_entry->failed = TRUE ;
        return FALSE ;
    }
    IPlace(p_entry, p_block) ;
    return TRUE ;
}

const T_byte8 *HdArtDetail(const T_byte8 *p_texel)
{
    uintptr_t texel = (uintptr_t)p_texel ;
    T_sword32 low = 0, high = (T_sword32)G_numLoaded - 1 ;

    if ((G_skySize != 0) && (texel >= (uintptr_t)G_skyColors) &&
            (texel < (uintptr_t)G_skyColors + G_skySize))
        return G_skyDetail + 3*(texel - (uintptr_t)G_skyColors) ;

    while (low <= high)  {
        T_sword32 middle = (low + high) >> 1 ;
        const T_hdEntry *p_entry = G_loadedEntries[middle] ;
        uintptr_t start = (uintptr_t)p_entry->texture.p_pixels[1] ;

        if (texel < start)
            high = middle - 1 ;
        else if (texel >= start + p_entry->colorSize)
            low = middle + 1 ;
        else
            return p_entry->texture.p_pixels[1] + p_entry->colorSize +
                    3*(texel - start) ;
    }
    return NULL ;
}

/* The entries are sorted by name. */
static T_hdEntry *ISearch(const T_byte8 *p_name)
{
    T_sword32 low = 0, high = (T_sword32)G_numEntries - 1 ;

    while (low <= high)  {
        T_sword32 middle = (low + high) >> 1 ;
        int compare = strncmp((const char *)p_name, G_entries[middle].name,
                HD_NAME_SIZE) ;

        if (compare == 0)
            return G_entries + middle ;
        if (compare < 0)
            high = middle - 1 ;
        else
            low = middle + 1 ;
    }
    return NULL ;
}

/* The slot of a picture, or the free one where it would go. */
static T_hdSlot *ISlot(const T_void *p_picture)
{
    T_word32 at = (T_word32)(((uintptr_t)p_picture >> 3) * 2654435761u) ;

    for (;; at++)  {
        T_hdSlot *p_slot = G_slots + (at & (HD_SLOTS-1)) ;

        if ((p_slot->p_picture == p_picture) || (p_slot->p_picture == NULL))
            return p_slot ;
    }
}

T_void HdArtSetEnabled(E_Boolean enabled)
{
    G_enabled = enabled ;
}

E_Boolean HdArtAvailable(T_void)
{
    ILoad() ;
    return (G_numEntries != 0) ? TRUE : FALSE ;
}

/* The slot to fill for a picture, or NULL if nothing needs saying. */
static T_hdSlot *IClaim(const T_void *p_picture, const T_hdEntry *p_entry)
{
    T_hdSlot *p_slot = ISlot(p_picture) ;

    if (p_slot->p_picture == NULL)  {
        if (p_entry == NULL)
            return NULL ;
        if (G_usedSlots >= HD_SLOTS*3/4)  {
            /* Old addresses piled up; pictures register again when next
               locked, as every map does. */
            memset(G_slots, 0, sizeof(G_slots)) ;
            G_usedSlots = 0 ;
            p_slot = ISlot(p_picture) ;
        }
        p_slot->p_picture = p_picture ;
        G_usedSlots++ ;
    }
    return p_slot ;
}

/* Fills the next free entry with a block that is already in memory. */
static T_hdEntry *ITakeIn(
              T_word16 a,
              T_word16 b,
              const T_byte8 *p_block,
              T_word32 tableSize,
              T_word32 colorSize)
{
    T_hdEntry *p_entry = G_added + G_numAdded++ ;

    p_entry->a = a ;
    p_entry->b = b ;
    p_entry->tableSize = tableSize ;
    p_entry->colorSize = colorSize ;
    p_entry->texture.cover = 4*colorSize ;
    IPlace(p_entry, (T_byte8 *)p_block) ;
    return p_entry ;
}

T_sword32 HdArtAdd(
              T_word16 a,
              T_word16 b,
              const T_byte8 *p_block,
              T_word32 tableSize,
              T_word32 colorSize,
              const T_byte8 *p_iconBlock,
              T_word32 iconTableSize,
              T_word32 iconColorSize)
{
    T_hdEntry *p_entry ;

    ILoad() ;
    if (G_loadedEntries == NULL)
        G_loadedEntries = calloc(HD_MOST_ADDED, sizeof(T_hdEntry *)) ;
    if ((G_loadedEntries == NULL) || (G_numAdded + 2 > HD_MOST_ADDED) ||
            (tableSize == 0) || (iconTableSize == 0))
        return -1 ;
    p_entry = ITakeIn(a, b, p_block, tableSize, colorSize) ;
    p_entry->p_icon = ITakeIn(a, b, p_iconBlock, iconTableSize,
            iconColorSize) ;
    return (T_sword32)(p_entry - G_added) ;
}

T_void HdArtNoteAdded(const T_void *p_picture, T_word16 number)
{
    T_hdSlot *p_slot ;

    if (number >= G_numAdded)
        return ;
    p_slot = IClaim(p_picture, G_added + number) ;
    p_slot->p_entry = G_added + number ;
}

T_void HdArtNote(const T_void *p_picture, const T_byte8 *p_name)
{
    T_hdEntry *p_entry ;
    T_hdSlot *p_slot ;

    ILoad() ;
    if (G_numEntries == 0)
        return ;

    p_entry = ISearch(p_name) ;
    p_slot = IClaim(p_picture, p_entry) ;
    if (p_slot == NULL)
        return ;
    /* Memory gets reused: the newest picture at an address wins. */
    p_slot->p_entry = p_entry ;
}

const T_hdTexture *HdArtFind(const T_void *p_picture, T_word16 a, T_word16 b)
{
    const T_hdSlot *p_slot ;

    if ((!G_enabled) || (G_numEntries + G_numAdded == 0) ||
            (p_picture == NULL))
        return NULL ;

    p_slot = ISlot(p_picture) ;
    if ((p_slot->p_picture == NULL) || (p_slot->p_entry == NULL) ||
            (p_slot->p_entry->a != a) || (p_slot->p_entry->b != b) ||
            (!IFetch(p_slot->p_entry)))
        return NULL ;
    return &p_slot->p_entry->texture ;
}

const T_hdTexture *HdArtFindIcon(const T_void *p_picture, T_word16 a, T_word16 b)
{
    const T_hdSlot *p_slot ;
    T_hdEntry *p_entry ;
    char name[HD_NAME_SIZE+1] ;

    if ((!G_enabled) || (G_numEntries + G_numAdded == 0) ||
            (p_picture == NULL))
        return NULL ;

    p_slot = ISlot(p_picture) ;
    if ((p_slot->p_picture == NULL) || (p_slot->p_entry == NULL))
        return NULL ;
    if (p_slot->p_entry->p_icon != NULL)
        return ((p_slot->p_entry->a == a) && (p_slot->p_entry->b == b)) ?
                &p_slot->p_entry->p_icon->texture : NULL ;
    if (strncmp(p_slot->p_entry->name, "OBJS/", 5) != 0)
        return NULL ;
    memcpy(name, p_slot->p_entry->name, sizeof(name)) ;
    memcpy(name, "ICON", 4) ;
    p_entry = ISearch((const T_byte8 *)name) ;
    if ((p_entry == NULL) || (p_entry->a != a) || (p_entry->b != b) ||
            (!IFetch(p_entry)))
        return NULL ;
    return &p_entry->texture ;
}

const T_hdTexture *HdArtFindOverlay(
        const T_void *p_picture,
        T_word16 *p_height,
        T_word16 *p_width)
{
    const T_hdSlot *p_slot ;

    if ((!G_enabled) || (G_numEntries == 0) || (p_picture == NULL))
        return NULL ;

    p_slot = ISlot(p_picture) ;
    if ((p_slot->p_picture == NULL) || (p_slot->p_entry == NULL) ||
            (p_slot->p_entry->tableSize == 0) || (!IFetch(p_slot->p_entry)))
        return NULL ;
    *p_height = p_slot->p_entry->a ;
    *p_width = p_slot->p_entry->b ;
    return &p_slot->p_entry->texture ;
}

/* 64 bit FNV-1a. */
static unsigned long long IHash(
                              unsigned long long value,
                              const T_byte8 *p_bytes,
                              T_word32 count)
{
    for (; count--; p_bytes++)
        value = (value ^ *p_bytes) * 0x100000001B3ULL ;
    return value ;
}

const T_hdTexture *HdArtFindBitmap(
        T_word16 width,
        T_word16 height,
        const T_byte8 *p_pixels)
{
    T_byte8 sizes[4] ;
    char name[HD_NAME_SIZE+1] ;
    unsigned long long value ;
    T_hdEntry *p_entry ;

    if ((!G_enabled) || (G_numEntries == 0) || (p_pixels == NULL))
        return NULL ;
    sizes[0] = (T_byte8)width ;
    sizes[1] = (T_byte8)(width >> 8) ;
    sizes[2] = (T_byte8)height ;
    sizes[3] = (T_byte8)(height >> 8) ;
    value = IHash(0xCBF29CE484222325ULL, sizes, 4) ;
    value = IHash(value, p_pixels, (T_word32)width * height) ;
    sprintf(name, "UI#%016llx", value) ;

    p_entry = ISearch((const T_byte8 *)name) ;
    if ((p_entry == NULL) || (p_entry->a != height) || (p_entry->b != width) ||
            (!IFetch(p_entry)))
        return NULL ;
    return &p_entry->texture ;
}

T_void HdArtForgetSky(T_void)
{
    free(G_skyDetail) ;
    G_skyDetail = NULL ;
    G_skyColors = NULL ;
    G_skySize = 0 ;
}

E_Boolean HdArtFillSky(
              const T_byte8 *p_name,
              T_byte8 *p_destination,
              T_word16 width,
              T_word16 height)
{
    T_hdEntry *p_entry ;
    const T_byte8 *p_colors, *p_detail ;
    T_word32 x, y, across, down, from, to, level ;

    HdArtForgetSky() ;
    if ((!G_enabled) || (width == 0) || (height == 0))
        return FALSE ;
    ILoad() ;
    p_entry = ISearch(p_name) ;
    if ((p_entry == NULL) || (p_entry->tableSize != 0))
        return FALSE ;
    level = HdArtLevel(((T_sword32)p_entry->a << 16) / height) ;
    if ((level == 0) || (!IFetch(p_entry)))
        return FALSE ;
    G_skyDetail = malloc(6 * (size_t)width * height) ;
    if (G_skyDetail == NULL)
        return FALSE ;

    /* The sky is stored as columns, down rows each. */
    down = (T_word32)p_entry->a << level ;
    across = (T_word32)p_entry->b << level ;
    p_colors = p_entry->texture.p_pixels[level] ;
    p_detail = p_entry->texture.p_pixels[1] + p_entry->colorSize +
            3*(p_colors - p_entry->texture.p_pixels[1]) ;

    to = 0 ;
    for (y=0; y<height; y++)  {
        for (x=0; x<2*(T_word32)width; x++, to++)  {
            T_word32 shown = (x < width) ? x : 2*(T_word32)width - 1 - x ;

            from = (shown * across / width) * down + y * down / height ;
            p_destination[to] = p_colors[from] ;
            memcpy(G_skyDetail + 3*to, p_detail + 3*from, 3) ;
        }
    }
    G_skyColors = p_destination ;
    G_skySize = to ;
    return TRUE ;
}

T_word16 HdArtLevel(T_sword32 step)
{
    /* The engine moves to a smaller copy of a texture from 1.75 texels a
       pixel on (0x1C000); the larger ones follow the same rule. */
    if (step < 0)
        step = -step ;
    if (step < 0x1C000/4)
        return 2 ;
    if (step < 0x1C000/2)
        return 1 ;
    return 0 ;
}
