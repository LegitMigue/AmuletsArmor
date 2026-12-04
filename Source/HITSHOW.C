/*-------------------------------------------------------------------------*
 * File:  HITSHOW.C
 *-------------------------------------------------------------------------*/
/**
 * The figures of the blows, over the 3D view.
 *
 *<!-----------------------------------------------------------------------*/
#include "3D_VIEW.H"
#include "HITSHOW.H"
#include "OVERDRAW.H"
#include "RESOURCE.H"
#include "TICKER.H"

#define MOST_HITS           24
/* In ticks, 70 a second. */
#define HIT_LASTS           80
#define TAKEN_ADDS_UP       35

#define COLOR_DEALT         COLOR_WHITE
#define COLOR_CRITICAL      COLOR_YELLOW

typedef struct {
    E_Boolean used ;
    E_Boolean taken ;       /* by the player; has no place in the world */
    T_word32 amount ;       /* hundredths */
    T_word32 critical ;     /* % of an ordinary blow, or 0 */
    T_word32 born ;
    T_sword32 x, y, z ;
    T_word16 slot ;         /* to keep blows in a row from covering others */
} T_hit ;

static T_hit G_hits[MOST_HITS] ;
static T_word16 G_nextSlot = 0 ;
static T_byte8 G_red = 0 ;

/* A free place, or the oldest. */
static T_hit *INewHit(T_void)
{
    T_word32 now = TickerGet() ;
    T_hit *p_hit = &G_hits[0] ;
    T_word16 i ;

    for (i=0; i<MOST_HITS; i++)  {
        if ((!G_hits[i].used) || (now - G_hits[i].born >= HIT_LASTS))  {
            p_hit = &G_hits[i] ;
            break ;
        }
        if (now - G_hits[i].born > now - p_hit->born)
            p_hit = &G_hits[i] ;
    }
    memset(p_hit, 0, sizeof(*p_hit)) ;
    p_hit->used = TRUE ;
    p_hit->born = now ;
    p_hit->slot = G_nextSlot++ ;
    return p_hit ;
}

T_void HitShowDealt(
           T_3dObject *p_target,
           T_word32 amount,
           T_word32 critical)
{
    T_hit *p_hit ;

    if ((amount == 0) || (p_target == NULL))
        return ;
    p_hit = INewHit() ;
    p_hit->amount = amount ;
    p_hit->critical = critical ;
    p_hit->x = ObjectGetX(p_target) ;
    p_hit->y = ObjectGetY(p_target) ;
    p_hit->z = ObjectGetZ(p_target) +
            (((T_sword32)ObjectGetHeight(p_target) * 3 / 4) << 16) ;
}

T_void HitShowTaken(T_word32 amount)
{
    T_word32 now = TickerGet() ;
    T_hit *p_hit ;
    T_word16 i ;

    if (amount == 0)
        return ;
    /* Harm that comes every moment, as from lava, adds up in one figure. */
    for (i=0; i<MOST_HITS; i++)
        if (G_hits[i].used && G_hits[i].taken &&
                (now - G_hits[i].born < TAKEN_ADDS_UP))  {
            G_hits[i].amount += amount ;
            return ;
        }
    p_hit = INewHit() ;
    p_hit->taken = TRUE ;
    p_hit->amount = amount ;
}

T_void HitShowClear(T_void)
{
    memset(G_hits, 0, sizeof(G_hits)) ;
}

/* The reddest color of the palette. */
static T_byte8 IRed(T_void)
{
    T_palette palette ;
    T_word16 i ;
    int score, best = -1000 ;

    GrGetPalette(0, 256, palette) ;
    for (i=1; i<256; i++)  {
        score = 2*palette[i][0] - 2*palette[i][1] - 2*palette[i][2] ;
        if (score > best)  {
            best = score ;
            G_red = (T_byte8)i ;
        }
    }
    return G_red ;
}

/* Health and harm are kept in hundredths.  Small figures keep a decimal, as
   the pages of the statistics do. */
static void IFigure(T_byte8 *p_text, const char *p_before, T_word32 amount)
{
    T_word32 tenths = (amount + 5) / 10 ;

    if (tenths == 0)
        tenths = 1 ;
    if (tenths < 1000)
        sprintf((char *)p_text, "%s%lu.%lu", p_before,
                (unsigned long)(tenths / 10), (unsigned long)(tenths % 10)) ;
    else
        sprintf((char *)p_text, "%s%lu", p_before,
                (unsigned long)((amount + 50) / 100)) ;
}

static T_void ICentered(
                  T_bitfont *p_font,
                  const T_byte8 *p_text,
                  T_sword32 x,
                  T_sword32 y,
                  T_word16 scale,
                  T_color color)
{
    T_sword32 width = (T_sword32)OverDrawTextWidth(p_font, p_text, scale) ;

    x -= width/2 ;
    if (x > OverDrawWidth() - width - scale)
        x = OverDrawWidth() - width - scale ;
    if (x < scale)
        x = scale ;
    OverDrawText(p_font, p_text, x, y, scale, color) ;
}

T_void HitShowDraw(T_void)
{
    T_resourceFile file ;
    T_resource font ;
    T_bitfont *p_font ;
    T_hit *p_hit ;
    T_word32 now = TickerGet(), age ;
    T_sword32 x, y, rise, tall ;
    T_word16 i, scale, big ;
    T_byte8 figure[24], word[32] ;
    T_byte8 red = 0 ;

    for (i=0; i<MOST_HITS; i++)
        if (G_hits[i].used && (now - G_hits[i].born >= HIT_LASTS))
            G_hits[i].used = FALSE ;
    for (i=0; (i<MOST_HITS) && (!G_hits[i].used); i++)
        ;
    if (i == MOST_HITS)
        return ;

    file = ResourceOpen("sample.res") ;
    font = ResourceFind(file, "FontMedium") ;
    p_font = ResourceLock(font) ;

    /* Four fifths of the size of the rest of the screen, and half as much
       again for a critical. */
    scale = (T_word16)((G_uiScale*4 + 2)/5) ;
    if (scale < 1)
        scale = 1 ;
    big = (T_word16)((scale*3 + 1)/2) ;

    for (i=0; i<MOST_HITS; i++)  {
        p_hit = &G_hits[i] ;
        if (!p_hit->used)
            continue ;
        age = now - p_hit->born ;
        rise = (T_sword32)(age * OverDrawHeight() / (HIT_LASTS*5)) ;
        if (p_hit->taken)  {
            if (red == 0)
                red = IRed() ;
            IFigure(figure, "-", p_hit->amount) ;
            ICentered(p_font, figure, OverDrawWidth()/2,
                    (OverDrawHeight()*3)/5 + rise, big, red) ;
            continue ;
        }
        if (!View3dProjectPoint(p_hit->x, p_hit->y, p_hit->z, &x, &y))
            continue ;
        x -= VIEW3D_CLIP_LEFT ;
        x += ((T_sword32)(p_hit->slot % 3) - 1) * 24 * scale ;
        IFigure(figure, "", p_hit->amount) ;
        tall = (T_sword32)p_font->height * (p_hit->critical ? big : scale) ;
        y -= rise + tall ;
        /* Someone close may be taller than the view. */
        if (y < OverDrawHeight()/6)
            y = OverDrawHeight()/6 - rise/2 ;
        if (y > OverDrawHeight() - tall - 4*scale)
            y = OverDrawHeight() - tall - 4*scale ;
        if (p_hit->critical)  {
            if (p_hit->critical % 100 < 5)
                sprintf((char *)word, "CRITICAL x%lu",
                        (unsigned long)(p_hit->critical / 100)) ;
            else
                sprintf((char *)word, "CRITICAL x%lu.%lu",
                        (unsigned long)(p_hit->critical / 100),
                        (unsigned long)((p_hit->critical % 100) / 10)) ;
            ICentered(p_font, word, x,
                    y - (T_sword32)(p_font->height + 1)*scale, scale,
                    COLOR_CRITICAL) ;
            ICentered(p_font, figure, x, y, big, COLOR_CRITICAL) ;
        } else {
            ICentered(p_font, figure, x, y, scale, COLOR_DEALT) ;
        }
    }

    ResourceUnlock(font) ;
    ResourceClose(file) ;
}

/*-------------------------------------------------------------------------*
 * End of File:  HITSHOW.C
 *-------------------------------------------------------------------------*/
