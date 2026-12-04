/*-------------------------------------------------------------------------*
 * File:  OVERDRAW.C
 *-------------------------------------------------------------------------*/
/**
 * Drawing over the 3D view at sizes of its own.
 *
 *<!-----------------------------------------------------------------------*/
#include "3D_VIEW.H"
#include "OVERDRAW.H"
#include "TRUECOL.H"

T_sword32 OverDrawWidth(T_void)
{
    return VIEW3D_CLIP_RIGHT - VIEW3D_CLIP_LEFT ;
}

T_sword32 OverDrawHeight(T_void)
{
    return VIEW3D_HEIGHT ;
}

/* One block of scale x scale pixels, cut to the view. */
static T_void IBlock(T_sword32 x, T_sword32 y, T_word16 scale, T_color color)
{
    T_sword32 right = x + scale, bottom = y + scale ;
    T_byte8 *p_row ;

    if (x < 0)
        x = 0 ;
    if (y < 0)
        y = 0 ;
    if (right > OverDrawWidth())
        right = OverDrawWidth() ;
    if (bottom > OverDrawHeight())
        bottom = OverDrawHeight() ;
    if ((x >= right) || (y >= bottom))
        return ;
    p_row = GrScreenGet() + (size_t)y*SCREEN_SIZE_X + x ;
    for (; y<bottom; y++, p_row+=SCREEN_SIZE_X)  {
        memset(p_row, color, right - x) ;
        TrueColorCover(p_row, right - x) ;
    }
}

T_void OverDrawBitmap(
           T_bitmap *p_bitmap,
           T_sword32 x,
           T_sword32 y,
           T_word16 scale,
           T_sword16 shade)
{
    T_word16 column, row ;
    const T_byte8 *p_pixel, *p_shade = NULL ;

    if (shade != OVERDRAW_AS_IS)
        p_shade = &P_shadeIndex[(((T_word16)shade >> 2) & 0x3F) << 8] ;
    p_pixel = p_bitmap->data ;
    for (row=0; row<p_bitmap->sizey; row++)
        for (column=0; column<p_bitmap->sizex; column++, p_pixel++)
            if (*p_pixel != 0)
                IBlock(x + column*scale, y + row*scale, scale,
                        p_shade ? p_shade[*p_pixel] : *p_pixel) ;
}

static T_void IString(
                  T_bitfont *p_font,
                  const T_byte8 *p_text,
                  T_sword32 x,
                  T_sword32 y,
                  T_word16 scale,
                  T_color color)
{
    T_word16 row, column, width ;
    const T_byte8 *p_glyph ;

    for (; *p_text; p_text++)  {
        width = p_font->widths[*p_text] ;
        p_glyph = &p_font->p_data[p_font->height * (T_word16)*p_text] ;
        for (row=0; row<p_font->height; row++)
            for (column=0; (column<width) && (column<8); column++)
                if (p_glyph[row] & (0x80 >> column))
                    IBlock(x + column*scale, y + row*scale, scale, color) ;
        x += (T_sword32)width*scale ;
    }
}

T_void OverDrawText(
           T_bitfont *p_font,
           const T_byte8 *p_text,
           T_sword32 x,
           T_sword32 y,
           T_word16 scale,
           T_color color)
{
    T_sword32 edge = (scale + 1)/2 ;
    int dx, dy ;

    for (dy=-1; dy<=1; dy++)
        for (dx=-1; dx<=1; dx++)
            if (dx || dy)
                IString(p_font, p_text, x + dx*edge, y + dy*edge, scale,
                        COLOR_BLACK) ;
    IString(p_font, p_text, x, y, scale, color) ;
}

T_word32 OverDrawTextWidth(
             T_bitfont *p_font,
             const T_byte8 *p_text,
             T_word16 scale)
{
    T_word32 width = 0 ;

    for (; *p_text; p_text++)
        width += p_font->widths[*p_text] ;
    return width * scale ;
}

/*-------------------------------------------------------------------------*
 * End of File:  OVERDRAW.C
 *-------------------------------------------------------------------------*/
