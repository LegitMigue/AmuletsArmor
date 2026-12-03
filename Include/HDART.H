/*-------------------------------------------------------------------------*
 * File:  HDART.H
 *-------------------------------------------------------------------------*/
/**
 * Optional enlarged copies of the wall, floor and ceiling textures and of
 * the object, creature, weapon, sky and interface pictures, read from HDART.DAT (built by
 * tools/hd_textures.py).  The game keeps using the original pictures for
 * everything; only the drawing looks here.  Each picture is read the first
 * time it is drawn.
 *
 *<!-----------------------------------------------------------------------*/
#ifndef _HDART_H_
#define _HDART_H_

#include "GENERAL.H"

/* Levels 1 and 2 are twice and four times the size of the original. */
#define HD_MAX_LEVEL 2

/* One column of an object: the rows it covers (first is HD_EMPTY if none)
   and where its first row is, counted from p_pixels[1]. */
#define HD_EMPTY 0xFFFF
typedef struct {
    T_word16 first, last ;
    T_word32 position ;
} T_hdColumn ;

typedef struct {
    /* [0] is not used.  For objects both levels point to the same place,
       and p_columns tells them apart. */
    const T_byte8 *p_pixels[HD_MAX_LEVEL+1] ;
    const T_hdColumn *p_columns[HD_MAX_LEVEL+1] ;    /* NULL for textures */
    /* Objects only: this far after a pixel is the byte
       telling how much of it the object covers.  Zero otherwise. */
    T_word32 cover ;
} T_hdTexture ;

T_void HdArtSetEnabled(E_Boolean enabled) ;

/* Is there a HDART.DAT to use? */
E_Boolean HdArtAvailable(T_void) ;

/* Tells which resource a picture that has just been locked came from. */
T_void HdArtNote(const T_void *p_picture, const T_byte8 *p_name) ;

/* Takes in the enlarged copies of an object picture that is not in the game's
   data: two blocks laid out as in HDART.DAT, the object and the object as the
   interface shows it, which must stay in memory.  Gives it a number, or -1 if
   there is no room. */
T_sword32 HdArtAdd(
              T_word16 a,
              T_word16 b,
              const T_byte8 *p_block,
              T_word32 tableSize,
              T_word32 colorSize,
              const T_byte8 *p_iconBlock,
              T_word32 iconTableSize,
              T_word32 iconColorSize) ;

/* Such a picture is in memory at an address. */
T_void HdArtNoteAdded(const T_void *p_picture, T_word16 number) ;

/* The enlarged copies of a picture whose header says sizes a and b, or NULL
   if there are none or they are turned off. */
const T_hdTexture *HdArtFind(const T_void *p_picture, T_word16 a, T_word16 b) ;

/* The copies made for showing an object in the interface, of a picture noted
   as an object.  NULL as above. */
const T_hdTexture *HdArtFindIcon(const T_void *p_picture, T_word16 a, T_word16 b) ;

/* The enlarged copies of a weapon picture, which carries no sizes of its own:
   they are given back.  NULL as above. */
const T_hdTexture *HdArtFindOverlay(
        const T_void *p_picture,
        T_word16 *p_height,
        T_word16 *p_width) ;

/* The enlarged copies of an interface picture, found by what it shows: width
   by height pixels, row by row.  Stored like textures.  NULL as above. */
const T_hdTexture *HdArtFindBitmap(
        T_word16 width,
        T_word16 height,
        const T_byte8 *p_pixels) ;

/* Fills a backdrop, twice width by height pixels with its right half
   mirrored, from the enlarged copy of the named sky.  FALSE if that is not
   wanted or there is none. */
E_Boolean HdArtFillSky(
              const T_byte8 *p_name,
              T_byte8 *p_destination,
              T_word16 width,
              T_word16 height) ;

/* The backdrop last filled is about to go away. */
T_void HdArtForgetSky(T_void) ;

/* For a texel of an enlarged copy, what to add to its color to get the true
   one: three signed bytes (red, green, blue) per texel from there on.  NULL
   for any other texel. */
const T_byte8 *HdArtDetail(const T_byte8 *p_texel) ;

/* The level worth using when one screen pixel covers step (16.16) texels of
   the original texture: 0 when the original is detailed enough. */
T_word16 HdArtLevel(T_sword32 step) ;

#endif
