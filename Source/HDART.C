/*-------------------------------------------------------------------------*
 * File:  HDART.C
 *-------------------------------------------------------------------------*/
/**
 * Optional enlarged textures; see HDART.H.  The file is loaded whole, the
 * first time it is wanted, outside the game's own memory manager.
 *
 *<!-----------------------------------------------------------------------*/
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "HDART.H"

#define HD_FILENAME     "HDART.DAT"
#define HD_NAME_SIZE    14
#define HD_HEADER_SIZE  12
#define HD_RECORD_SIZE  26
#define HD_SLOTS        16384       /* a power of two */

typedef struct {
    char name[HD_NAME_SIZE+1] ;
    T_word16 a, b ;
    T_hdTexture texture ;
} T_hdEntry ;

typedef struct {
    const T_void *p_picture ;
    const T_hdEntry *p_entry ;      /* NULL: this picture has no copies */
} T_hdSlot ;

static E_Boolean G_enabled = FALSE ;
static E_Boolean G_loaded = FALSE ;
static T_byte8 *G_data = NULL ;
static T_hdEntry *G_entries = NULL ;
static T_word32 G_numEntries = 0 ;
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
    FILE *fp ;
    long size ;
    T_word32 count, i ;

    if (G_loaded)
        return ;
    G_loaded = TRUE ;

    fp = fopen(HD_FILENAME, "rb") ;
    if (fp == NULL)
        return ;
    fseek(fp, 0, SEEK_END) ;
    size = ftell(fp) ;
    fseek(fp, 0, SEEK_SET) ;
    if (size > HD_HEADER_SIZE)
        G_data = malloc(size) ;
    if ((G_data != NULL) && (fread(G_data, 1, size, fp) != (size_t)size))  {
        free(G_data) ;
        G_data = NULL ;
    }
    fclose(fp) ;
    if (G_data == NULL)
        return ;

    count = IRead(G_data+8, 4) ;
    if ((memcmp(G_data, "AAHD1", 6) != 0) || (count > 0xFFFF) ||
            (HD_HEADER_SIZE + count*HD_RECORD_SIZE > (T_word32)size))
        return ;
    G_entries = calloc(count, sizeof(T_hdEntry)) ;
    if (G_entries == NULL)
        return ;

    for (i=0; i<count; i++)  {
        const T_byte8 *p = G_data + HD_HEADER_SIZE + i*HD_RECORD_SIZE ;
        T_hdEntry *p_entry = G_entries + G_numEntries ;
        T_word32 offset2 = IRead(p+18, 4) ;
        T_word32 offset4 = IRead(p+22, 4) ;
        T_word32 area ;

        memcpy(p_entry->name, p, HD_NAME_SIZE) ;
        p_entry->a = (T_word16)IRead(p+14, 2) ;
        p_entry->b = (T_word16)IRead(p+16, 2) ;
        area = (T_word32)p_entry->a * p_entry->b ;
        if ((offset2 + 4*area > (T_word32)size) ||
                (offset4 + 16*area > (T_word32)size))
            continue ;
        p_entry->texture.p_pixels[1] = G_data + offset2 ;
        p_entry->texture.p_pixels[2] = G_data + offset4 ;
        G_numEntries++ ;
    }
}

/* The entries are sorted by name. */
static const T_hdEntry *ISearch(const T_byte8 *p_name)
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

T_void HdArtNote(const T_void *p_picture, const T_byte8 *p_name)
{
    const T_hdEntry *p_entry ;
    T_hdSlot *p_slot ;

    ILoad() ;
    if (G_numEntries == 0)
        return ;

    p_entry = ISearch(p_name) ;
    p_slot = ISlot(p_picture) ;
    if (p_slot->p_picture == NULL)  {
        if (p_entry == NULL)
            return ;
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
    /* Memory gets reused: the newest picture at an address wins. */
    p_slot->p_entry = p_entry ;
}

const T_hdTexture *HdArtFind(const T_void *p_picture, T_word16 a, T_word16 b)
{
    const T_hdSlot *p_slot ;

    if ((!G_enabled) || (G_numEntries == 0) || (p_picture == NULL))
        return NULL ;

    p_slot = ISlot(p_picture) ;
    if ((p_slot->p_picture == NULL) || (p_slot->p_entry == NULL) ||
            (p_slot->p_entry->a != a) || (p_slot->p_entry->b != b))
        return NULL ;
    return &p_slot->p_entry->texture ;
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
