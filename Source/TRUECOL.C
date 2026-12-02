/*-------------------------------------------------------------------------*
 * File:  TRUECOL.C
 *-------------------------------------------------------------------------*/
/**
 * True color light for the 3D view; see TRUECOL.H.
 *
 * A note is the position in the shade table, P_shadeIndex: the light level
 * times 256 plus the texel.  Zero (darkest level, texel 0) means none.
 *
 *<!-----------------------------------------------------------------------*/
#include <stdlib.h>
#include <string.h>
#include "3D_VIEW.H"
#include "GRAPHICS.H"
#include "PICS.H"
#include "TRUECOL.H"

#define LEVELS          64
#define NOTES           (LEVELS*256)
#define ANIMATED_COLORS 224     /* from here on, colors change while running */
#define BASE_PALETTE    "VIEW00.PAL"

static E_Boolean G_enabled = FALSE ;
static T_word16 *G_notes = NULL ;
static T_word32 G_width = 0, G_height = 0 ; /* of the frame buffer noted */
static E_Boolean G_haveView = FALSE ;

/* How much of each color component the game's shade table keeps at each
   light level, in 16.16; and the colors it never darkens. */
static T_word32 G_light[LEVELS][3] ;
static E_Boolean G_glows[256] ;
static E_Boolean G_haveLight = FALSE ;

/* The color of every note under the current palette. */
static T_word32 G_colors[NOTES] ;
static T_byte8 G_colorsPalette[768] ;
static E_Boolean G_haveColors = FALSE ;

/* Measures the shade table, so the light falls off as it always has. */
static E_Boolean IMeasureLight(T_void)
{
    T_resource res ;
    const T_byte8 *p_palette ;
    T_word32 level, c, part ;

    p_palette = (const T_byte8 *)PictureLockData(BASE_PALETTE, &res) ;
    if (p_palette == NULL)
        return FALSE ;

    /* Lamps and the like keep their color in the dark. */
    for (c=0; c<256; c++)  {
        const T_byte8 *p = p_palette + 3*c ;

        G_glows[c] = ((c < ANIMATED_COLORS) &&
                (P_shadeIndex[16*256 + c] == c) &&
                ((p[0]&63) + (p[1]&63) + (p[2]&63) > 48)) ? TRUE : FALSE ;
    }

    for (level=0; level<LEVELS; level++)  {
        for (part=0; part<3; part++)  {
            T_word32 shaded = 0, plain = 0 ;

            for (c=1; c<ANIMATED_COLORS; c++)  {
                if (G_glows[c])
                    continue ;
                shaded += p_palette[3*P_shadeIndex[level*256 + c] + part] & 63 ;
                plain += p_palette[3*c + part] & 63 ;
            }
            G_light[level][part] = (plain != 0) ?
                    (T_word32)(((double)shaded * 65536.0) / plain) : 65536 ;
        }
    }

    PictureUnlockAndUnfind(res) ;
    return TRUE ;
}

static T_void IMakeColors(const T_byte8 *p_palette)
{
    T_word32 level, c, part ;

    for (level=0; level<LEVELS; level++)  {
        for (c=0; c<256; c++)  {
            T_word32 color = 0xFF000000u ;
            /* Animated colors go through the shade table, as always. */
            T_word32 source = (c < ANIMATED_COLORS) ?
                    c : P_shadeIndex[level*256 + c] ;
            E_Boolean full = ((c >= ANIMATED_COLORS) || G_glows[c]) ?
                    TRUE : FALSE ;

            for (part=0; part<3; part++)  {
                T_word32 value = (p_palette[3*source + part] & 63) << 2 ;

                if (!full)
                    value = (value * G_light[level][part] + 0x8000) >> 16 ;
                if (value > 255)
                    value = 255 ;
                color |= value << (8*part) ;
            }
            G_colors[level*256 + c] = color ;
        }
    }
}

T_void TrueColorSetEnabled(E_Boolean enabled)
{
    if (enabled == G_enabled)
        return ;
    G_enabled = enabled ;
    G_haveView = FALSE ;
}

T_void TrueColorBeginView(
           const T_byte8 *p_view,
           T_word16 width,
           T_word16 height)
{
    T_word32 offset, y ;

    if (!G_enabled)
        return ;
    if (G_notes == NULL)  {
        G_notes = malloc(sizeof(T_word16) *
                (T_word32)MAX_SCREEN_SIZE_X * MAX_SCREEN_SIZE_Y) ;
        if (G_notes == NULL)
            return ;
        G_width = 0 ;
    }
    if (!G_haveLight)  {
        if (!IMeasureLight())
            return ;
        G_haveLight = TRUE ;
    }

    if ((!G_haveView) || (G_width != SCREEN_SIZE_X) ||
            (G_height != SCREEN_SIZE_Y))  {
        G_width = SCREEN_SIZE_X ;
        G_height = SCREEN_SIZE_Y ;
        memset(G_notes, 0, sizeof(T_word16) * G_width * G_height) ;
        G_haveView = TRUE ;
    }

    offset = (T_word32)(p_view - GrGetFrameBuffer()) ;
    for (y=0; y<height; y++, offset+=G_width)
        memset(G_notes + offset, 0, sizeof(T_word16) * width) ;
}

/* Where to note p_pixel, or NULL when it is not on the frame buffer. */
static T_word16 *INoteAt(const T_byte8 *p_pixel, T_word32 count, T_word32 step)
{
    const T_byte8 *p_base ;
    T_word32 offset ;

    if ((!G_enabled) || (!G_haveView) || (count == 0) ||
            (G_width != SCREEN_SIZE_X) || (G_height != SCREEN_SIZE_Y))
        return NULL ;
    p_base = GrGetFrameBuffer() ;
    if (p_pixel < p_base)
        return NULL ;
    offset = (T_word32)(p_pixel - p_base) ;
    if (offset + (count-1)*step >= G_width * G_height)
        return NULL ;
    return G_notes + offset ;
}

T_void TrueColorColumn(
           const T_byte8 *p_shade,
           T_word32 count,
           T_word32 offset,
           T_word32 step,
           const T_byte8 *p_pixel,
           const T_byte8 *p_texture,
           T_word32 mask,
           E_Boolean holes)
{
    T_word16 *p_note = INoteAt(p_pixel, count, SCREEN_SIZE_X) ;
    T_word32 row ;

    if (p_note == NULL)
        return ;
    row = (T_word32)(p_shade - P_shadeIndex) ;
    if (row > NOTES-256)
        return ;

    for (; count--; p_note+=SCREEN_SIZE_X, offset+=step)  {
        T_byte8 c = p_texture[(offset >> 16) & mask] ;

        if ((!holes) || c)
            *p_note = (T_word16)(row + c) ;
    }
}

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
           E_Boolean holes)
{
    T_word16 *p_note = INoteAt(p_pixel, count, 1) ;
    T_word32 row ;

    if (p_note == NULL)
        return ;
    row = (T_word32)(p_shade - P_shadeIndex) ;
    if (row > NOTES-256)
        return ;

    for (; count--; p_note++, x+=stepX, y+=stepY)  {
        T_byte8 c = p_texture[(((x >> 16) & maskX) << shift) |
                ((y >> 16) & maskY)] ;

        if ((!holes) || c)
            *p_note = (T_word16)(row + c) ;
    }
}

E_Boolean TrueColorPrepare(
              const T_byte8 *p_screen,
              const T_byte8 *p_palette)
{
    if ((!G_enabled) || (!G_haveView) || (p_screen != GrGetFrameBuffer()) ||
            (G_width != SCREEN_SIZE_X) || (G_height != SCREEN_SIZE_Y))
        return FALSE ;

    if ((!G_haveColors) || (memcmp(G_colorsPalette, p_palette, 768) != 0))  {
        memcpy(G_colorsPalette, p_palette, 768) ;
        IMakeColors(p_palette) ;
        G_haveColors = TRUE ;
    }
    return TRUE ;
}

T_void TrueColorLine(
           T_word32 *p_destination,
           const T_byte8 *p_screen,
           T_word32 line,
           const T_word32 *p_palette32)
{
    const T_byte8 *p_from = p_screen + line*G_width ;
    const T_word16 *p_note = G_notes + line*G_width ;
    T_word32 x ;

    for (x=0; x<G_width; x++)  {
        T_word16 note = p_note[x] ;
        T_byte8 pixel = p_from[x] ;

        p_destination[x] = (note && (P_shadeIndex[note] == pixel)) ?
                G_colors[note] : p_palette32[pixel] ;
    }
}
