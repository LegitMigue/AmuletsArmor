/*-------------------------------------------------------------------------*
 * File:  NEWART.C
 *-------------------------------------------------------------------------*/
/**
 * Pictures of the new objects; see NEWART.H and, for the file's layout,
 * tools/new_icons.py.  The whole file is kept in memory, outside the game's
 * own memory manager.
 *
 *<!-----------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "HDART.H"
#include "LOOT.H"
#include "NEWART.H"
#include "OBJECT.H"

#define NEWART_FILENAME     "NEWART.DAT"
#define HEADER_SIZE         12
#define RECORD_SIZE         32
#define MOST_PICTURES       1000

static E_Boolean G_loaded = FALSE ;
static T_byte8 *G_data = NULL ;
static T_word32 G_size = 0 ;
static T_word32 G_count = 0 ;
/* Of each record, the number its enlarged copies were given, plus one. */
static T_word16 G_copies[MOST_PICTURES] ;

static T_word32 IWord(T_word32 at)
{
    return (T_word32)G_data[at] | ((T_word32)G_data[at+1] << 8) |
            ((T_word32)G_data[at+2] << 16) | ((T_word32)G_data[at+3] << 24) ;
}

static T_void ILoad(T_void)
{
    FILE *p_file ;
    long size ;

    if (G_loaded)
        return ;
    G_loaded = TRUE ;

    p_file = fopen(NEWART_FILENAME, "rb") ;
    if (p_file == NULL)
        return ;
    if ((fseek(p_file, 0, SEEK_END) == 0) &&
            ((size = ftell(p_file)) > HEADER_SIZE) &&
            (fseek(p_file, 0, SEEK_SET) == 0) &&
            ((G_data = malloc((size_t)size)) != NULL) &&
            (fread(G_data, 1, (size_t)size, p_file) == (size_t)size) &&
            (memcmp(G_data, "AAART2", 7) == 0))  {
        G_size = (T_word32)size ;
        G_count = IWord(8) ;
        if ((G_count > MOST_PICTURES) ||
                (HEADER_SIZE + G_count*RECORD_SIZE > G_size))
            G_count = 0 ;
    }
    fclose(p_file) ;
}

/* Does a block, given by its three words in a record, lie in the file? */
static E_Boolean IBlockFits(T_word32 at)
{
    T_word32 block = IWord(at) ;
    T_word32 table = IWord(at+4) ;
    T_word32 colors = IWord(at+8) ;

    return ((block <= G_size) && (table <= G_size - block) &&
            (colors <= (G_size - block - table) / 5)) ? TRUE : FALSE ;
}

/* The record of an object type, or 0 if it has no picture. */
static T_word32 IRecord(T_word16 objectType)
{
    T_word16 number = objectType & OBJECT_TYPE_BASIC_MASK ;
    T_word16 index ;
    T_word32 record, at, size ;

    /* Only new objects borrow a look; the color is in the type, not here. */
    if (LootArtType(number) == number)
        return 0 ;
    ILoad() ;
    index = LootIndex(objectType) ;
    if (index >= G_count)
        return 0 ;
    record = HEADER_SIZE + (T_word32)index*RECORD_SIZE ;
    at = IWord(record) ;
    size = IWord(record+4) ;
    if ((size <= 4) || (at > G_size) || (size > G_size - at) ||
            (!IBlockFits(record+8)) || (!IBlockFits(record+20)))
        return 0 ;
    return record ;
}

E_Boolean NewArtHas(T_word16 objectType)
{
    return (IRecord(objectType) != 0) ? TRUE : FALSE ;
}

T_byte8 *NewArtPicture(T_word16 objectType)
{
    T_word32 record = IRecord(objectType) ;
    T_word16 index, height, width ;
    T_byte8 *p_picture ;

    if (record == 0)
        return NULL ;
    index = LootIndex(objectType) ;
    p_picture = G_data + IWord(record) ;
    height = (T_word16)(p_picture[0] | (p_picture[1] << 8)) ;
    width = (T_word16)(p_picture[2] | (p_picture[3] << 8)) ;
    p_picture += 4 ;
    if (G_copies[index] == 0)
        G_copies[index] = (T_word16)(1 + HdArtAdd(height, width,
                G_data + IWord(record+8), IWord(record+12),
                IWord(record+16),
                G_data + IWord(record+20), IWord(record+24),
                IWord(record+28))) ;
    if (G_copies[index] != 0)
        HdArtNoteAdded(p_picture, (T_word16)(G_copies[index] - 1)) ;
    return p_picture ;
}
