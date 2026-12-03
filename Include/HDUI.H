/*-------------------------------------------------------------------------*
 * File:  HDUI.H
 *-------------------------------------------------------------------------*/
/**
 * Draws interface pictures from their enlarged copies (see HDART.H).
 *
 *<!-----------------------------------------------------------------------*/
#ifndef _HDUI_H_
#define _HDUI_H_

#include "GENERAL.H"
#include "GRAPHICS.H"

/* Draws over a bitmap just drawn: its upper left width by height pixels,
   the first of them at p_screen.  With masked, pixels of color 0 were left
   alone.  p_shade is the shade table row used, or NULL. */
T_void HdUiDraw(
           const T_bitmap *p_bitmap,
           T_byte8 *p_screen,
           T_word16 width,
           T_word16 height,
           E_Boolean masked,
           const T_byte8 *p_shade) ;

#endif
