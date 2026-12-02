/*-------------------------------------------------------------------------*
 * File:  HDART.H
 *-------------------------------------------------------------------------*/
/**
 * Optional enlarged copies of the wall, floor and ceiling textures, read
 * from HDART.DAT (built by tools/hd_textures.py).  The game keeps using the
 * original pictures for everything; only the drawing looks here.
 *
 *<!-----------------------------------------------------------------------*/
#ifndef _HDART_H_
#define _HDART_H_

#include "GENERAL.H"

/* Levels 1 and 2 are twice and four times the size of the original. */
#define HD_MAX_LEVEL 2

typedef struct {
    const T_byte8 *p_pixels[HD_MAX_LEVEL+1] ;   /* [0] is not used */
} T_hdTexture ;

T_void HdArtSetEnabled(E_Boolean enabled) ;

/* Is there a HDART.DAT to use? */
E_Boolean HdArtAvailable(T_void) ;

/* Tells which resource a picture that has just been locked came from. */
T_void HdArtNote(const T_void *p_picture, const T_byte8 *p_name) ;

/* The enlarged copies of a picture whose header says sizes a and b, or NULL
   if there are none or they are turned off. */
const T_hdTexture *HdArtFind(const T_void *p_picture, T_word16 a, T_word16 b) ;

/* The level worth using when one screen pixel covers step (16.16) texels of
   the original texture: 0 when the original is detailed enough. */
T_word16 HdArtLevel(T_sword32 step) ;

#endif
