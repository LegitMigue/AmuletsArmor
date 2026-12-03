/*-------------------------------------------------------------------------*
 * File:  HDUI.C
 *-------------------------------------------------------------------------*/
/**
 * Enlarged interface pictures; see HDUI.H.  The game draws each pixel of a
 * bitmap as a square of G_uiScale screen pixels; this fills those squares
 * from the larger copy instead.
 *
 *<!-----------------------------------------------------------------------*/
#include "HDART.H"
#include "HDUI.H"
#include "TRUECOL.H"

T_void HdUiDraw(
           const T_bitmap *p_bitmap,
           T_byte8 *p_screen,
           T_word16 width,
           T_word16 height,
           E_Boolean masked,
           const T_byte8 *p_shade)
{
    const T_hdTexture *p_hd ;
    const T_byte8 *p_colors, *p_detail ;
    T_word32 scale = G_uiScale ;
    T_word32 level, factor, down, x, y, sx, sy, at ;

    if (scale < 2)
        return ;
    p_hd = HdArtFindBitmap(p_bitmap->sizex, p_bitmap->sizey, p_bitmap->data) ;
    if (p_hd == NULL)
        return ;
    level = (scale > 2) ? 2 : 1 ;
    factor = 1 << level ;
    down = (T_word32)p_bitmap->sizey << level ;
    p_colors = p_hd->p_pixels[level] ;
    p_detail = HdArtDetail(p_colors) ;

    for (y=0; y<height; y++)  {
        for (sy=0; sy<scale; sy++)  {
            T_byte8 *p_to = p_screen + (y*scale + sy)*SCREEN_SIZE_X ;
            T_word32 v = y*factor + ((2*sy + 1)*factor) / (2*scale) ;

            for (x=0; x<width; x++)  {
                if (masked && (p_bitmap->data[y*p_bitmap->sizex + x] == 0))
                    continue ;
                for (sx=0; sx<scale; sx++)  {
                    T_byte8 *p_pixel = p_to + x*scale + sx ;

                    at = (x*factor + ((2*sx + 1)*factor) / (2*scale))*down + v ;
                    if (p_shade != NULL)  {
                        *p_pixel = p_shade[p_colors[at]] ;
                    } else {
                        *p_pixel = p_colors[at] ;
                        TrueColorPixel(p_pixel, p_colors[at],
                                p_detail ? p_detail + 3*at : NULL) ;
                    }
                }
            }
        }
    }
}
