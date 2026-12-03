/*-------------------------------------------------------------------------*
 * File:  HDUI.H
 *-------------------------------------------------------------------------*/
/**
 * Draws interface pictures, and objects shown in the interface, from their
 * enlarged copies (see HDART.H).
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

/* Draws an object picture (columns, see GrDrawCompressedBitmap) as the
   interface shows it, from its copy made for that; FALSE if there is none to
   use, and nothing is drawn.  Its upper left corner goes at x, y and it takes
   stepX, stepY (16.16) pixels of the original per pixel shown; left, top,
   right, bottom (end excluded) bound what is drawn.  All of these are in
   320x200 coordinates. */
E_Boolean HdUiDrawObject(
              const T_bitmap *p_bitmap,
              T_sword32 x,
              T_sword32 y,
              T_sword32 left,
              T_sword32 top,
              T_sword32 right,
              T_sword32 bottom,
              T_sword32 stepX,
              T_sword32 stepY) ;

/* The equipment figure is made of pieces that touch, and their blended edges
   would let the background through where they meet.  So first add every
   piece, at its place in 320x200 coordinates (p_colorize may be NULL), then
   fill: the inside of the whole shape gets its original colors, for the
   enlarged pieces to be drawn over. */
T_void HdUiFigureAdd(
           const T_bitmap *p_bitmap,
           T_sword32 x,
           T_sword32 y,
           const T_byte8 *p_colorize) ;

T_void HdUiFigureFill(T_void) ;

#endif
