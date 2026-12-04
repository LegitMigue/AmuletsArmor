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
#include "HDART.H"
#include "PICS.H"
#include "TRUECOL.H"

#define LEVELS          64
#define NOTES           (LEVELS*256)
#define UNSHADED        LEVELS  /* the extra "level" of glowing colors */
#define ANIMATED_COLORS 224     /* from here on, colors change while running */
/* Added to a note: the pixel only partly covers what G_under describes. */
#define BLENDED         0x8000
#define BASE_PALETTE    "VIEW00.PAL"

static E_Boolean G_enabled = FALSE ;
static T_word16 *G_notes = NULL ;
/* Beside each note, the detail of an enlarged texel: red, green and blue in
   the low three bytes, as signed values.  Zero means none. */
static T_word32 *G_details = NULL ;
/* For blended pixels: how much they cover, and what was there before. */
typedef struct {
    T_word32 detail ;
    T_word16 note ;
    T_byte8 pixel ;
    T_byte8 cover ;
} T_under ;
static T_under *G_under = NULL ;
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
/* What a byte of detail is worth at each level under that palette. */
static T_sword16 G_adjust[LEVELS+1][3][256] ;
static T_word32 G_basePaletteSum = 0 ;
static T_byte8 G_basePalette[768] ;
static E_Boolean G_haveColors = FALSE ;

/* Measures the shade table, so the light falls off as it always has. */
static E_Boolean IMeasureLight(T_void)
{
    T_resource res ;
    const T_byte8 *p_palette ;
    T_word32 level, c, part ;

    if (P_shadeIndex == NULL)       /* not loaded yet */
        return FALSE ;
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

    memcpy(G_basePalette, p_palette, sizeof(G_basePalette)) ;
    G_basePaletteSum = 0 ;
    for (c=0; c<3*ANIMATED_COLORS; c++)
        G_basePaletteSum += p_palette[c] & 63 ;

    PictureUnlockAndUnfind(res) ;
    return TRUE ;
}

/* Detail follows the light, and fades with the picture. */
static T_void IMakeAdjustments(const T_byte8 *p_palette)
{
    T_word32 level, part, value, sum = 0 ;
    double fade ;

    for (value=0; value<3*ANIMATED_COLORS; value++)
        sum += p_palette[value] & 63 ;
    fade = (G_basePaletteSum != 0) ? (double)sum / G_basePaletteSum : 1.0 ;
    if (fade > 1.0)
        fade = 1.0 ;

    for (level=0; level<=LEVELS; level++)  {
        for (part=0; part<3; part++)  {
            double light = (level == UNSHADED) ?
                    fade : fade * G_light[level][part] / 65536.0 ;

            for (value=0; value<256; value++)
                G_adjust[level][part][value] = (T_sword16)
                        (((value < 128) ? (int)value : (int)value-256) * light) ;
        }
    }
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

/* Gets the notes ready for the screen as it is now. */
static E_Boolean IPrepareNotes(T_void)
{
    if (!G_enabled)
        return FALSE ;
    if (G_notes == NULL)  {
        G_notes = malloc(sizeof(T_word16) *
                (T_word32)MAX_SCREEN_SIZE_X * MAX_SCREEN_SIZE_Y) ;
        G_details = malloc(sizeof(T_word32) *
                (T_word32)MAX_SCREEN_SIZE_X * MAX_SCREEN_SIZE_Y) ;
        G_under = malloc(sizeof(T_under) *
                (T_word32)MAX_SCREEN_SIZE_X * MAX_SCREEN_SIZE_Y) ;
        if ((G_notes == NULL) || (G_details == NULL) || (G_under == NULL))  {
            free(G_notes) ;
            free(G_details) ;
            free(G_under) ;
            G_notes = NULL ;
            G_details = NULL ;
            G_under = NULL ;
            return FALSE ;
        }
        G_width = 0 ;
    }
    if (!G_haveLight)  {
        if (!IMeasureLight())
            return FALSE ;
        G_haveLight = TRUE ;
    }

    if ((!G_haveView) || (G_width != SCREEN_SIZE_X) ||
            (G_height != SCREEN_SIZE_Y))  {
        G_width = SCREEN_SIZE_X ;
        G_height = SCREEN_SIZE_Y ;
        memset(G_notes, 0, sizeof(T_word16) * G_width * G_height) ;
        G_haveView = TRUE ;
    }
    return TRUE ;
}

T_void TrueColorBeginView(
           const T_byte8 *p_view,
           T_word16 width,
           T_word16 height)
{
    T_word32 offset, y ;

    if (!IPrepareNotes())
        return ;
    offset = (T_word32)(p_view - GrGetFrameBuffer()) ;
    for (y=0; y<height; y++, offset+=G_width)
        memset(G_notes + offset, 0, sizeof(T_word16) * width) ;
}

static T_word32 IDetail(const T_byte8 *p_detail, T_word32 texel)
{
    if (p_detail == NULL)
        return 0 ;
    p_detail += 3*texel ;
    return 0x01000000u | p_detail[0] | ((T_word32)p_detail[1] << 8) |
            ((T_word32)p_detail[2] << 16) ;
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
    if ((p_pixel < p_base) || (p_pixel >= p_base + (size_t)G_width*G_height))
        return NULL ;
    offset = (T_word32)(p_pixel - p_base) ;
    if (offset + (count-1)*step >= G_width * G_height)
        return NULL ;
    return G_notes + offset ;
}

T_void TrueColorSpan(
           const T_byte8 *p_shade,
           T_word32 count,
           const T_byte8 *p_pixel,
           const T_byte8 *p_source)
{
    T_word16 *p_note = INoteAt(p_pixel, count, 1) ;
    const T_byte8 *p_detail ;
    T_word32 *p_noteDetail ;
    T_word32 row, i ;

    if (p_note == NULL)
        return ;
    row = (T_word32)(p_shade - P_shadeIndex) ;
    if (row > NOTES-256)
        return ;

    p_detail = HdArtDetail(p_source) ;
    p_noteDetail = G_details + (p_note - G_notes) ;

    for (i=0; i<count; i++)  {
        p_note[i] = (T_word16)(row + p_source[i]) ;
        p_noteDetail[i] = IDetail(p_detail, i) ;
    }
}

T_void TrueColorPixel(
           const T_byte8 *p_pixel,
           T_byte8 color,
           const T_byte8 *p_detail)
{
    T_word16 *p_note ;

    /* Menus draw before there has been any 3D view. */
    if ((!G_haveView) || (G_width != SCREEN_SIZE_X) ||
            (G_height != SCREEN_SIZE_Y))  {
        if (!IPrepareNotes())
            return ;
    }
    p_note = INoteAt(p_pixel, 1, 1) ;
    if (p_note == NULL)
        return ;
    *p_note = (T_word16)(NOTES + color) ;
    G_details[p_note - G_notes] = IDetail(p_detail, 0) ;
}

/* A color component of the base palette, with a byte of detail. */
static int IShown(T_byte8 color, int part, T_word32 detail)
{
    int value = (G_basePalette[3*color + part] & 63) << 2 ;

    if (detail)  {
        int amount = (detail >> (8*part)) & 255 ;

        value += (amount < 128) ? amount : amount-256 ;
    }
    return (value < 0) ? 0 : (value > 255) ? 255 : value ;
}

T_void TrueColorBlend(
           T_byte8 *p_pixel,
           T_byte8 color,
           const T_byte8 *p_detail,
           T_byte8 cover)
{
    T_word16 *p_note ;
    T_word32 own, under = 0, detail = 0x01000000u ;
    T_byte8 behind ;
    int mixed[3] ;
    int part, c, best = -1 ;
    long closest = 0 ;

    /* Colors that change while running are left whole, to go on changing. */
    if (color >= ANIMATED_COLORS)  {
        if (cover < 128)
            return ;
        cover = 255 ;
    }
    /* A whole pixel of the color already there goes the long way too, so
       that it gets another one (see below). */
    if ((cover == 255) &&
            ((color >= ANIMATED_COLORS) || (*p_pixel != color)))  {
        *p_pixel = color ;
        TrueColorPixel(p_pixel, color, p_detail) ;
        return ;
    }
    if ((!G_haveView) || (G_width != SCREEN_SIZE_X) ||
            (G_height != SCREEN_SIZE_Y))
        IPrepareNotes() ;
    p_note = INoteAt(p_pixel, 1, 1) ;
    if (p_note == NULL)  {
        if (cover >= 128)  {
            *p_pixel = color ;
        }
        return ;
    }

    behind = *p_pixel ;
    if (((*p_note & BLENDED) == 0) && (*p_note >= NOTES) &&
            (behind == (T_byte8)(*p_note - NOTES)))
        under = G_details[p_note - G_notes] ;
    own = IDetail(p_detail, 0) ;
    for (part=0; part<3; part++)
        mixed[part] = (cover*IShown(color, part, own) +
                (255-cover)*IShown(behind, part, under) + 127) / 255 ;

    /* Never the color behind: when that is painted again, this note has to
       stop counting. */
    for (c=1; c<ANIMATED_COLORS; c++)  {
        int r, g, b ;
        long distance ;

        if (c == behind)
            continue ;
        r = mixed[0] - IShown((T_byte8)c, 0, 0) ;
        g = mixed[1] - IShown((T_byte8)c, 1, 0) ;
        b = mixed[2] - IShown((T_byte8)c, 2, 0) ;
        distance = 3L*r*r + 4L*g*g + 2L*b*b ;
        if ((best < 0) || (distance < closest))  {
            best = c ;
            closest = distance ;
        }
    }
    for (part=0; part<3; part++)  {
        int amount = mixed[part] - IShown((T_byte8)best, part, 0) ;

        if (amount < -128)
            amount = -128 ;
        if (amount > 127)
            amount = 127 ;
        detail |= (T_word32)(amount & 255) << (8*part) ;
    }
    *p_pixel = (T_byte8)best ;
    *p_note = (T_word16)(NOTES + best) ;
    G_details[p_note - G_notes] = detail ;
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
    const T_byte8 *p_detail ;
    T_word32 *p_noteDetail ;
    T_word32 row ;

    if (p_note == NULL)
        return ;
    row = (T_word32)(p_shade - P_shadeIndex) ;
    if (row > NOTES-256)
        return ;

    p_detail = HdArtDetail(p_texture) ;
    p_noteDetail = G_details + (p_note - G_notes) ;

    for (; count--; p_note+=SCREEN_SIZE_X, p_noteDetail+=SCREEN_SIZE_X,
            offset+=step)  {
        T_word32 texel = (offset >> 16) & mask ;
        T_byte8 c = p_texture[texel] ;

        if ((!holes) || c)  {
            *p_note = (T_word16)(row + c) ;
            *p_noteDetail = IDetail(p_detail, texel) ;
        }
    }
}

T_void TrueColorCoveredColumn(
           const T_byte8 *p_shade,
           T_sword32 count,
           T_sword32 offset,
           T_sword32 step,
           T_byte8 *p_pixel,
           const T_byte8 *p_colors,
           const T_byte8 *p_cover,
           T_sword32 first,
           T_sword32 last)
{
    T_word16 *p_note = NULL ;
    const T_byte8 *p_detail ;
    T_word32 row = 0, at = 0 ;

    for (; (count > 0) && ((offset >> 16) < first); count--, offset+=step)
        p_pixel += SCREEN_SIZE_X ;
    if ((count <= 0) || (step <= 0) || (last < first))
        return ;
    if ((offset >> 16) > last)
        return ;
    /* Only the rows there are, so that all of them can be noted. */
    if (count > ((((last+1) << 16) - 1 - offset) / step) + 1)
        count = ((((last+1) << 16) - 1 - offset) / step) + 1 ;

    p_note = INoteAt(p_pixel, (T_word32)count, SCREEN_SIZE_X) ;
    if (p_note != NULL)  {
        row = (T_word32)(p_shade - P_shadeIndex) ;
        if (row > NOTES-256)
            p_note = NULL ;
        else
            at = (T_word32)(p_note - G_notes) ;
    }
    p_detail = HdArtDetail(p_colors + first) ;

    for (; count--; offset+=step, p_pixel+=SCREEN_SIZE_X, at+=SCREEN_SIZE_X)  {
        T_sword32 texel = offset >> 16 ;
        T_byte8 c = p_colors[texel] ;
        T_byte8 cover = p_cover[texel] ;

        if (!c)
            continue ;
        if (p_note == NULL)  {
            if (cover >= 128)
                *p_pixel = p_shade[c] ;
            continue ;
        }
        if (cover < 255)  {
            T_under *p_under = G_under + at ;

            /* What shows now stays underneath; of two blended pixels, the
               one that shows most. */
            if (((G_notes[at] & BLENDED) == 0) || (p_under->cover >= 128))  {
                p_under->note = (T_word16)(G_notes[at] & ~BLENDED) ;
                p_under->detail = G_details[at] ;
                p_under->pixel = *p_pixel ;
            }
            p_under->cover = cover ;
        }
        *p_pixel = p_shade[c] ;
        G_notes[at] = (T_word16)((row + c) | ((cover < 255) ? BLENDED : 0)) ;
        G_details[at] = IDetail(p_detail, (T_word32)(texel - first)) ;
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
    const T_byte8 *p_detail ;
    T_word32 *p_noteDetail ;
    T_word32 row ;

    if (p_note == NULL)
        return ;
    row = (T_word32)(p_shade - P_shadeIndex) ;
    if (row > NOTES-256)
        return ;

    p_detail = HdArtDetail(p_texture) ;
    p_noteDetail = G_details + (p_note - G_notes) ;

    for (; count--; p_note++, p_noteDetail++, x+=stepX, y+=stepY)  {
        T_word32 texel = (((x >> 16) & maskX) << shift) | ((y >> 16) & maskY) ;
        T_byte8 c = p_texture[texel] ;

        if ((!holes) || c)  {
            *p_note = (T_word16)(row + c) ;
            *p_noteDetail = IDetail(p_detail, texel) ;
        }
    }
}

T_void TrueColorCover(const T_byte8 *p_pixel, T_word32 count)
{
    T_word16 *p_note = INoteAt(p_pixel, count, 1) ;

    if (p_note != NULL)
        memset(p_note, 0, sizeof(T_word16) * count) ;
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
        IMakeAdjustments(p_palette) ;
        G_haveColors = TRUE ;
    }
    return TRUE ;
}

static T_word32 IAdjust(T_word32 color, int shift, T_sword16 amount)
{
    int value = (int)((color >> shift) & 255) + amount ;

    if (value < 0)
        value = 0 ;
    if (value > 255)
        value = 255 ;
    return (T_word32)value << shift ;
}

static T_word32 IDetailed(T_word32 color, T_word32 detail, T_word32 level)
{
    if (!detail)
        return color ;
    return 0xFF000000u |
            IAdjust(color, 0, G_adjust[level][0][detail & 255]) |
            IAdjust(color, 8, G_adjust[level][1][(detail >> 8) & 255]) |
            IAdjust(color, 16, G_adjust[level][2][(detail >> 16) & 255]) ;
}

static T_word32 IColor(T_word16 note, T_word32 detail)
{
    return IDetailed(G_colors[note], detail,
            G_glows[note & 255] ? UNSHADED : (T_word32)(note >> 8)) ;
}

/* The 32 bit color of a pixel with the given note and detail. */
static T_word32 IShow(
           T_word16 note,
           T_word32 detail,
           T_byte8 pixel,
           const T_word32 *p_palette32)
{
    if (note >= NOTES)
        return (pixel == (T_byte8)(note-NOTES)) ?
                IDetailed(p_palette32[pixel], detail, UNSHADED) :
                p_palette32[pixel] ;
    return (note && (P_shadeIndex[note] == pixel)) ?
            IColor(note, detail) : p_palette32[pixel] ;
}

static T_word32 IBlend(T_word32 over, T_word32 under, T_word32 cover)
{
    T_word32 color = 0xFF000000u ;
    int shift ;

    for (shift=0; shift<24; shift+=8)
        color |= ((cover*((over >> shift) & 255) +
                (255-cover)*((under >> shift) & 255) + 127) / 255) << shift ;
    return color ;
}

T_void TrueColorLine(
           T_word32 *p_destination,
           const T_byte8 *p_screen,
           T_word32 line,
           const T_word32 *p_palette32)
{
    const T_byte8 *p_from = p_screen + line*G_width ;
    const T_word16 *p_note = G_notes + line*G_width ;
    const T_word32 *p_detail = G_details + line*G_width ;
    const T_under *p_under = G_under + line*G_width ;
    T_word32 x ;

    for (x=0; x<G_width; x++)  {
        T_word16 note = p_note[x] ;
        T_byte8 pixel = p_from[x] ;

        if (!(note & BLENDED))  {
            p_destination[x] = IShow(note, p_detail[x], pixel, p_palette32) ;
        } else {
            note = (T_word16)(note & ~BLENDED) ;
            /* Drawn over since?  Then there is nothing to blend. */
            if (P_shadeIndex[note] != pixel)
                p_destination[x] = p_palette32[pixel] ;
            else
                p_destination[x] = IBlend(
                        IColor(note, p_detail[x]),
                        IShow(p_under[x].note, p_under[x].detail,
                                p_under[x].pixel, p_palette32),
                        p_under[x].cover) ;
        }
    }
}
