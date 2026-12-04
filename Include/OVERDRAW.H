/* Drawing over the 3D view at sizes of its own, finer than the 320x200
   steps of the 1997 routines.  Everything here is in screen pixels, measured
   from the upper left corner of the view while its overlay is being drawn. */
#ifndef _OVERDRAW_H_
#define _OVERDRAW_H_

#include "general.h"
#include "GRAPHICS.H"

/* The part of the view on show. */
T_sword32 OverDrawWidth(T_void) ;
T_sword32 OverDrawHeight(T_void) ;

/* A picture with 0 as see-through, each pixel scale x scale.  A shade of
   0 to 255 darkens or lightens it as GrDrawShadedAndMaskedBitmap does;
   OVERDRAW_AS_IS leaves its colors. */
#define OVERDRAW_AS_IS      (-1)

T_void OverDrawBitmap(
           T_bitmap *p_bitmap,
           T_sword32 x,
           T_sword32 y,
           T_word16 scale,
           T_sword16 shade) ;

/* Text in the font set with GrSetBitFont, with a black edge. */
T_void OverDrawText(
           T_bitfont *p_font,
           const T_byte8 *p_text,
           T_sword32 x,
           T_sword32 y,
           T_word16 scale,
           T_color color) ;

T_word32 OverDrawTextWidth(
             T_bitfont *p_font,
             const T_byte8 *p_text,
             T_word16 scale) ;

#endif
