/*-------------------------------------------------------------------------*
 * File:  TRUECOL.H
 *-------------------------------------------------------------------------*/
/**
 * Optional true color light for the 3D view.
 *
 * The game draws in 256 colors as always.  Beside that, the drawing of
 * walls, floors, ceilings, sky, solid objects and interface pictures notes which texel and light level went into each
 * pixel.  When the picture is shown, a pixel that still holds what was
 * noted is lit in true color; anything drawn over it (see through things,
 * the weapon, menus, text) no longer matches and is shown as it is.
 *
 *<!-----------------------------------------------------------------------*/
#ifndef _TRUECOL_H_
#define _TRUECOL_H_

#include "GENERAL.H"

T_void TrueColorSetEnabled(E_Boolean enabled) ;

/* Forgets the notes for the 3D view, which is about to be drawn again.
   p_view is its top left pixel in the frame buffer. */
/* Pixels drawn over the view show their plain palette color. */
T_void TrueColorCover(const T_byte8 *p_pixel, T_word32 count) ;

T_void TrueColorBeginView(
           const T_byte8 *p_view,
           T_word16 width,
           T_word16 height) ;

/* Notes a column just drawn: count pixels from p_pixel downward, taking
   texels p_texture[(offset>>16)&mask] lit through the shade table row
   p_shade.  With holes, texel 0 was not drawn. */
T_void TrueColorColumn(
           const T_byte8 *p_shade,
           T_word32 count,
           T_word32 offset,
           T_word32 step,
           const T_byte8 *p_pixel,
           const T_byte8 *p_texture,
           T_word32 mask,
           E_Boolean holes) ;

/* The same for a row of floor or ceiling, with texels
   p_texture[(((x>>16)&maskX)<<shift) | ((y>>16)&maskY)]. */
T_void TrueColorRow(
           const T_byte8 *p_shade,
           T_word32 count,
           T_word32 x,
           T_word32 y,
           T_word32 stepX,
           T_word32 stepY,
           const T_byte8 *p_pixel,
           const T_byte8 *p_texture,
           T_word32 maskX,
           T_word32 maskY,
           T_word16 shift,
           E_Boolean holes) ;

/* Notes count pixels in a row just copied from p_source through the shade
   table row p_shade. */
T_void TrueColorSpan(
           const T_byte8 *p_shade,
           T_word32 count,
           const T_byte8 *p_pixel,
           const T_byte8 *p_source) ;

/* Notes one pixel shown unshaded in the given color, with the detail of an
   enlarged texel (see HdArtDetail; may be NULL). */
T_void TrueColorPixel(
           const T_byte8 *p_pixel,
           T_byte8 color,
           const T_byte8 *p_detail) ;

/* Draws a pixel that covers cover (0 to 255) of what is there, as
   TrueColorPixel would note it.  Without true color it is drawn when it
   covers at least half, and not at all otherwise. */
T_void TrueColorBlend(
           T_byte8 *p_pixel,
           T_byte8 color,
           const T_byte8 *p_detail,
           T_byte8 cover) ;

/* Draws a column of an object whose copy says how much of each pixel it
   covers: rows first to last of p_colors and p_cover, from the row at offset
   (16.16), step apart, lit through the shade table row p_shade, count screen
   pixels from p_pixel downward.  A partly covered pixel is blended, when the
   frame is shown, with what was there; without true color it is drawn when
   covered at least half. */
T_void TrueColorCoveredColumn(
           const T_byte8 *p_shade,
           T_sword32 count,
           T_sword32 offset,
           T_sword32 step,
           T_byte8 *p_pixel,
           const T_byte8 *p_colors,
           const T_byte8 *p_cover,
           T_sword32 first,
           T_sword32 last) ;

/* Called by the platform layer to show a frame.  TrueColorPrepare takes
   the current palette (256 times 6 bit red, green, blue) and says whether
   there is anything to light; then each line is converted to 32 bit pixels
   with red in the lowest byte.  p_palette32 holds the plain palette in
   that form. */
E_Boolean TrueColorPrepare(
              const T_byte8 *p_screen,
              const T_byte8 *p_palette) ;

T_void TrueColorLine(
           T_word32 *p_destination,
           const T_byte8 *p_screen,
           T_word32 line,
           const T_word32 *p_palette32) ;

#endif
