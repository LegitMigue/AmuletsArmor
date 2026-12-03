/*-------------------------------------------------------------------------*
 * File:  HDUI.C
 *-------------------------------------------------------------------------*/
/**
 * Enlarged interface pictures; see HDUI.H.  The game draws each pixel of a
 * bitmap as a square of G_uiScale screen pixels; this fills those squares
 * from the larger copy instead.
 *
 *<!-----------------------------------------------------------------------*/
#include <string.h>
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

E_Boolean HdUiDrawObject(
              const T_bitmap *p_bitmap,
              T_sword32 x,
              T_sword32 y,
              T_sword32 left,
              T_sword32 top,
              T_sword32 right,
              T_sword32 bottom,
              T_sword32 stepX,
              T_sword32 stepY)
{
    const T_hdTexture *p_hd ;
    const T_byte8 *p_detail ;
    T_sword32 scale = G_uiScale ;
    T_sword32 height, width, px, py, firstX, lastX, firstY, lastY ;
    T_byte8 *p_screen = (T_byte8 *)GrScreenGet() ;
    T_word16 level ;

    if ((scale < 2) || (stepX <= 0) || (stepY <= 0))
        return FALSE ;
    /* Rotated, as these pictures are: sizex is the height. */
    height = p_bitmap->sizex ;
    width = p_bitmap->sizey ;
    p_hd = HdArtFindIcon(p_bitmap->data, (T_word16)height, (T_word16)width) ;
    if ((p_hd == NULL) || (p_hd->p_columns[1] == NULL))
        return FALSE ;
    level = (scale > 2) ? 2 : 1 ;

    /* The area to fill, then in screen pixels. */
    if (left < -(T_sword32)G_uiMarginX)
        left = -(T_sword32)G_uiMarginX ;
    if (right > 320 + (T_sword32)G_uiMarginX)
        right = 320 + (T_sword32)G_uiMarginX ;
    if (top < 0)
        top = 0 ;
    if (bottom > 200)
        bottom = 200 ;
    firstX = ((x > left) ? x : left) * scale ;
    firstY = ((y > top) ? y : top) * scale ;
    lastX = right * scale ;
    lastY = bottom * scale ;

    for (px=firstX; px<lastX; px++)  {
        T_sword32 u = (T_sword32)(((2*(long long)(px - x*scale) + 1) *
                ((long long)stepX << level)) / (2*scale*65536LL)) ;
        const T_hdColumn *p_column ;
        const T_byte8 *p_colors ;

        if (u >= (width << level))
            break ;
        p_column = p_hd->p_columns[level] + u ;
        if (p_column->first == HD_EMPTY)
            continue ;
        p_colors = p_hd->p_pixels[level] + p_column->position ;
        p_detail = HdArtDetail(p_colors) ;

        for (py=firstY; py<lastY; py++)  {
            T_sword32 v = (T_sword32)(((2*(long long)(py - y*scale) + 1) *
                    ((long long)stepY << level)) / (2*scale*65536LL)) ;
            T_byte8 *p_pixel ;
            T_byte8 color ;

            if (v >= (height << level) || v > p_column->last)
                break ;
            if (v < p_column->first)
                continue ;
            color = p_colors[v - p_column->first] ;
            if (!color)
                continue ;
            p_pixel = p_screen + py*SCREEN_SIZE_X + px ;
            TrueColorBlend(p_pixel, color, p_detail ?
                    p_detail + 3*(v - p_column->first) : NULL,
                    p_hd->cover ? p_colors[p_hd->cover + v - p_column->first] :
                            255) ;
        }
    }
    return TRUE ;
}

/* A column of an object picture, as in GRAPHICS.C. */
typedef struct {
    T_word16 offset ;
    T_byte8 start, end ;
} T_figureColumn ;

/* The figure being put together: the original color of each of its pixels,
   zero where there is none. */
static T_byte8 G_figure[200][320] ;
static T_sword32 G_figureLeft = 320, G_figureTop = 200 ;
static T_sword32 G_figureRight = 0, G_figureBottom = 0 ;

T_void HdUiFigureAdd(
           const T_bitmap *p_bitmap,
           T_sword32 x,
           T_sword32 y,
           const T_byte8 *p_colorize)
{
    const T_figureColumn *p_entry = (const T_figureColumn *)p_bitmap->data ;
    T_sword32 column, row ;

    for (column=0; column<p_bitmap->sizey; column++, p_entry++)  {
        const T_byte8 *p_from ;

        if ((p_entry->start == 255) || (x+column < 0) || (x+column >= 320))
            continue ;
        p_from = ((const T_byte8 *)p_bitmap) + p_entry->offset ;
        for (row=p_entry->start; row<=p_entry->end; row++, p_from++)  {
            if ((!*p_from) || (y+row < 0) || (y+row >= 200))
                continue ;
            G_figure[y+row][x+column] =
                    p_colorize ? p_colorize[*p_from] : *p_from ;
            if (x+column < G_figureLeft)
                G_figureLeft = x+column ;
            if (x+column >= G_figureRight)
                G_figureRight = x+column+1 ;
            if (y+row < G_figureTop)
                G_figureTop = y+row ;
            if (y+row >= G_figureBottom)
                G_figureBottom = y+row+1 ;
        }
    }
}

T_void HdUiFigureFill(T_void)
{
    T_byte8 *p_screen = (T_byte8 *)GrScreenGet() ;
    T_sword32 scale = G_uiScale ;
    T_sword32 x, y, dx, dy, sx, sy ;

    for (y=G_figureTop; (scale >= 2) && (y<G_figureBottom); y++)  {
        for (x=G_figureLeft; x<G_figureRight; x++)  {
            E_Boolean inside = ((x > 0) && (x < 319) && (y > 0) && (y < 199)) ?
                    TRUE : FALSE ;

            for (dy=-1; inside && (dy<=1); dy++)
                for (dx=-1; dx<=1; dx++)
                    if (!G_figure[y+dy][x+dx])
                        inside = FALSE ;
            if (!inside)
                continue ;
            for (sy=0; sy<scale; sy++)  {
                T_byte8 *p_pixel = p_screen +
                        (y*scale + sy)*SCREEN_SIZE_X + x*scale ;

                for (sx=0; sx<scale; sx++, p_pixel++)  {
                    *p_pixel = G_figure[y][x] ;
                    TrueColorPixel(p_pixel, G_figure[y][x], NULL) ;
                }
            }
        }
    }

    for (y=G_figureTop; y<G_figureBottom; y++)
        memset(G_figure[y], 0, sizeof(G_figure[y])) ;
    G_figureLeft = 320 ;
    G_figureTop = 200 ;
    G_figureRight = 0 ;
    G_figureBottom = 0 ;
}
