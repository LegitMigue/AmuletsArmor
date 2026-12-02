/*-------------------------------------------------------------------------*
 * File:  OVERLAY.C
 *-------------------------------------------------------------------------*/
/**
 * The player's weapon and hands are shown using the Overlay system.
 * It also handles the animation as an attack sequence is performed.
 * There is one animation per weapon type.
 *
 * @addtogroup OVERLAY 
 * @brief Overlay Animation
 * @see http://www.amuletsandarmor.com/AALicense.txt
 * @{
 *
 *<!-----------------------------------------------------------------------*/
#include "OVERLAY.H"
#include "RESOURCE.H"
#include "PICS.H"
#include "TICKER.H"
#include "GRAPHICS.H"
#include "HDART.H"
#include "TRUECOL.H"

#define MAX_IMAGES 32
#define MAX_LAYERS 3
#define MAX_IMAGE_LENGTH     140

#define ANIMATION_IMAGE_NONE 0xFF

#define ANIMATION_IMAGE_TRANSLUCENT   0x01


typedef struct {
    T_sword16 xOffset ;
    T_sword16 yOffset ;
    T_byte8 imageNumber ;
    T_byte8 flags ;
} T_animationFrame ;

typedef struct {
    T_word16 lengthAnimation ;
    T_byte8 imageNames[MAX_IMAGES][16] ;
    T_animationFrame animation[MAX_LAYERS][MAX_IMAGE_LENGTH] ;
} T_overlayAnimation ;

static T_byte8 *G_images[MAX_IMAGES] ;
static T_resource G_imageResources[MAX_IMAGES] ;

static T_overlayAnimation *G_animation ;
static T_resource G_animationResource ;

static E_Boolean G_haveAnimation = FALSE ;
static E_Boolean G_isAnimating = FALSE ;

static T_word16 G_frame = 0 ;
static T_sword32 G_frameFraction = 0 ;

/* Globals: */
static T_overlayCallback G_callback = NULL ;
static E_Boolean G_init = FALSE ;
static T_word32 G_speed = 65536 ;
static T_word32 G_lastTimeUpdate = 0 ;
static T_word16 G_animationNumber ;

/* Internal prototypes: */
static T_void IUnlockAnimation(T_void) ;
static T_void ILockAnimation(T_byte8 *prefix) ;
static T_void IDrawLayer(
                  T_word16 left,
                  T_word16 top,
                  T_word16 right,
                  T_word16 bottom,
                  T_sword16 xOffset,
                  T_sword16 yOffset,
                  T_animationFrame *p_frame) ;

static E_Boolean G_translucencyMode = FALSE ;

/*-------------------------------------------------------------------------*
 * Routine:  OverlayInitialize
 *-------------------------------------------------------------------------*/
/**
 *  OverlayInitialize sets up the basics for the overlay manager.
 *
 *<!-----------------------------------------------------------------------*/
T_void OverlayInitialize(T_void)
{
    DebugRoutine("OverlayInitialize") ;
    DebugCheck(G_init == FALSE) ;

    G_init = TRUE ;
    G_callback = NULL ;
    G_haveAnimation = FALSE ;
    G_isAnimating = FALSE ;
    OverlaySetTranslucencyMode(FALSE) ;

    DebugEnd() ;
}

/*-------------------------------------------------------------------------*
 * Routine:  OverlayFinish
 *-------------------------------------------------------------------------*/
/**
 *  OverlayFinish cleans up the overlay module afterwards.
 *
 *<!-----------------------------------------------------------------------*/
T_void OverlayFinish(T_void)
{
    DebugRoutine("OverlayFinish") ;
    DebugCheck(G_init == TRUE) ;

    IUnlockAnimation() ;

    G_init = FALSE ;

    DebugEnd() ;
}

/*-------------------------------------------------------------------------*
 * Routine:  OverlaySetCallback
 *-------------------------------------------------------------------------*/
/**
 *  OverlaySetCallback declares the function to call when the overlay
 *  has completed the animation.
 *
 *  @param p_callback -- Callback to call when done
 *
 *<!-----------------------------------------------------------------------*/
T_void OverlaySetCallback(T_overlayCallback p_callback)
{
    DebugRoutine("OverlaySetCallback") ;

    G_callback = p_callback ;

    DebugEnd() ;
}

/*-------------------------------------------------------------------------*
 * Routine:  OverlaySetAnimation
 *-------------------------------------------------------------------------*/
/**
 *  OverlaySetAnimation declares the animation to be used for the
 *  next overlay cycle and the overlay at the beginning.
 *
 *  @param animationNumber -- Number of the animation to use
 *
 *<!-----------------------------------------------------------------------*/
T_void OverlaySetAnimation(T_word16 animationNumber)
{
    static char *names[ANIMATION_NUMBER_UNKNOWN] = {
        "FIST",
        "SWORD",
        "AXE",
        "MAGIC",
        "XBOW",
        "MACE",
        "DAGGER",
        "STAFF",
        "WAND",
        "NULL"
    } ;

    char filename[80] ;
    char prefix[80] ;

    DebugRoutine("OverlaySetAnimation") ;
    DebugCheck(animationNumber < ANIMATION_NUMBER_UNKNOWN) ;
    DebugCheck(G_init == TRUE) ;

    sprintf(
        prefix,
        "WEAPONS/%s",
        names[animationNumber]) ;
    sprintf(
        filename,
        "WEAPONS/%s/Info",
        names[animationNumber],
        names[animationNumber]) ;

    /* If in the middle of an animation, immediately call the */
    /* callback routine to say that the attack is complete. */
    if (G_frame != 0)
        if (G_callback)
            G_callback(G_animationNumber, 0) ;

    IUnlockAnimation() ;
    G_animation = (T_overlayAnimation *)
                      PictureLockData(filename, &G_animationResource) ;
    ILockAnimation(prefix) ;
    G_animationNumber = animationNumber ;

    DebugEnd() ;
}

/*-------------------------------------------------------------------------*
 * Routine:  OverlayAnimate
 *-------------------------------------------------------------------------*/
/**
 *  OverlayAnimate starts an animation cycle.
 *
 *  @param speed -- Speed of animation where 65536 is
 *      normal speed, 32768 is half, and
 *      131072 is double.
 *
 *<!-----------------------------------------------------------------------*/
T_void OverlayAnimate(T_word32 speed)
{
    DebugRoutine("OverlayAnimate") ;
    DebugCheck(G_init == TRUE) ;
    DebugCheck(speed > 256) ;

    /* Set the flags to allow the animation to go. */
    if (G_haveAnimation)  {
        G_frame = 0 ;
        G_frameFraction = FALSE ;
        G_isAnimating = TRUE ;
        G_lastTimeUpdate = TickerGet() ;
        G_speed = speed ;
    }

    DebugEnd() ;
}

/*-------------------------------------------------------------------------*
 * Routine:  OverlayUpdate
 *-------------------------------------------------------------------------*/
/**
 *  OverlayUpdate updates the animation of the overlay (if there is one).
 *
 *<!-----------------------------------------------------------------------*/
T_void OverlayUpdate(E_Boolean isPaused)
{
    T_sword32 delta ;
    T_sword32 time ;
    T_word16 lastFrame ;

    DebugRoutine("OverlayUpdate") ;

    /* Do we have an animation and are we to animate? */
    if ((G_haveAnimation) && (G_isAnimating))  {
        time = TickerGet() ;
        delta = time - G_lastTimeUpdate ;
        G_lastTimeUpdate = time ;

        if (!isPaused) {
            /* If on a slow computer, we'll slow it down a little. */
            if (delta > 35)
                delta = 35 ;

            /* Multiply our speed factor. */
            delta *= G_speed ;

            /* Add in our timing. */
            G_frameFraction += delta ;

            /* Get the current frame and hold onto it. */
            lastFrame = G_frame ;

            /* Pull out what frame we now are on. */
            G_frame = (G_frameFraction >> 16) ;

            /* Clip to the upper limit. */
            if (G_frame >= G_animation->lengthAnimation)
                G_frame = G_animation->lengthAnimation ;

            /* Check for flags in the middle of where */
            /* we were and where we are about to go. */
            if (G_callback)  {
                for (; (lastFrame < G_frame) &&
                         (lastFrame < MAX_IMAGE_LENGTH);
                       lastFrame++)  {
                    if (G_animation->animation[0][lastFrame].flags)  {
                        G_callback(
                            G_animationNumber,
                            G_animation->animation[0][lastFrame].flags) ;
    //MessageAdd("Overlay with flags") ;
                    }
                }
            }

            /* If we are over the limit, end the animation. */
            /* Otherwise we are done. */
            if (G_frame >= G_animation->lengthAnimation)  {
                G_frame = 0 ;
                G_isAnimating = FALSE ;

                /* Tell them about the end of the animation, if */
                /* there is a "they" */
                if (G_callback)
                    G_callback(G_animationNumber, 0) ;
    //MessageAdd("Overlay done.") ;
            }
            }
    }

    DebugEnd() ;
}

/* added, jda */
E_Boolean OverlayIsDone(T_void)
{
    return (!G_isAnimating);
}


/*-------------------------------------------------------------------------*
 * Routine:  IUnlockAnimation
 *-------------------------------------------------------------------------*/
/**
 *  IUnlockAnimation releases all the graphics needed for an animation.
 *
 *<!-----------------------------------------------------------------------*/
static T_void IUnlockAnimation(T_void)
{
    T_word16 i ;

    DebugRoutine("IUnlockAnimation") ;

    if (G_haveAnimation)  {
        for (i=0; i<MAX_IMAGES; i++)  {
            if (G_images[i])  {
//printf("Unlocking image %d: %s, %p\n",i, G_animation->imageNames[i], G_imageResources[i]) ;
//fflush(stdout) ;
                PictureUnlockAndUnfind(G_imageResources[i]) ;
                G_imageResources[i] = RESOURCE_BAD ;
                G_images[i] = NULL ;
            }
        }

        PictureUnlockAndUnfind(G_animationResource) ;

        G_haveAnimation = FALSE ;
    }

    DebugEnd() ;
}

/*-------------------------------------------------------------------------*
 * Routine:  ILockAnimation
 *-------------------------------------------------------------------------*/
/**
 *  IUnlockAnimation brings in all the graphics needed for an animation.
 *
 *  @param prefix -- Prefix directory to find resources
 *
 *<!-----------------------------------------------------------------------*/
static T_void ILockAnimation(T_byte8 *prefix)
{
    T_word16 i ;
    char filename[80] ;

    DebugRoutine("ILockAnimation") ;

    for (i=0; i<MAX_IMAGES; i++)  {
        if (G_animation->imageNames[i][0])  {
            sprintf(
                filename,
                "%s/%s",
                prefix,
                G_animation->imageNames[i]) ;
//printf("%d) Image %s\n", i, filename) ;
            G_images[i] =
                PictureLockData(
                    filename,
                    &G_imageResources[i]) ;
            if (G_images[i])
                HdArtNote(G_images[i], (T_byte8 *)filename) ;
//printf("    %p %p\n", G_images[i], G_imageResources[i]) ;
        }
    }
    G_haveAnimation = TRUE ;
    G_frame = 0 ;
    G_isAnimating = FALSE ;

    DebugEnd() ;
}

/*-------------------------------------------------------------------------*
 * Routine:  OverlayDraw
 *-------------------------------------------------------------------------*/
/**
 *  OverlayDraw is called to draw the current frame on the screen at the
 *  given offset and with the give bounds.
 *
 *  @param left -- Upper left of bounding view
 *  @param top -- Upper left of bounding view
 *  @param right -- Lower right of bounding view
 *  @param bottom -- Lower right of bounding view
 *  @param xOffset -- X Offset of picture
 *  @param yOffset -- Y Offset of picture
 *
 *<!-----------------------------------------------------------------------*/
T_void OverlayDraw(
           T_word16 left,
           T_word16 top,
           T_word16 right,
           T_word16 bottom,
           T_sword16 xOffset,
           T_sword16 yOffset)
{
    T_word16 layer ;
    T_animationFrame *p_frame ;

    DebugRoutine("OverlayDraw") ;
    DebugCheck(G_frame < G_animation->lengthAnimation) ;

    if (G_haveAnimation)  {
        for (layer=0; layer < MAX_LAYERS; layer++)  {
            p_frame = &G_animation->animation[layer][G_frame] ;

            IDrawLayer(
                left,
                top,
                right,
                bottom,
                xOffset,
                yOffset,
                p_frame) ;
        }
    }

    DebugEnd() ;
}

/* The weapon pictures are laid out for the original 312x148 view, and parts
   of them are meant to fall outside it.  A widescreen view enlarges them by
   the ratio of the widths, around the bottom center, so that their edges
   still meet the edges of the view.  Without margins nothing changes. */
#define OVERLAY_VIEW_WIDTH      312
#define OVERLAY_VIEW_HEIGHT     148

/* Physical position of a picture coordinate that is `offset` from the pivot,
   which lands on the logical screen position `pivot`. */
static T_sword32 IOverlayScale(T_sword32 offset, T_sword32 pivot)
{
    T_sword32 numerator ;
    T_sword32 quotient ;

    numerator = offset * G_uiScale * (OVERLAY_VIEW_WIDTH + 2*G_uiMarginX) ;
    quotient = numerator / OVERLAY_VIEW_WIDTH ;
    /* Round down, also left of / above the pivot. */
    if ((numerator < 0) && (quotient * OVERLAY_VIEW_WIDTH != numerator))
        quotient-- ;

    return pivot * G_uiScale + quotient ;
}

/* Rounds down, also below zero. */
static T_sword32 IFloorDivide(T_sword32 value, T_sword32 divider)
{
    T_sword32 quotient = value / divider ;

    if ((value < 0) && (quotient * divider != value))
        quotient-- ;
    return quotient ;
}

/* Draws a layer from the enlarged copy of its picture, if there is one worth
   using; says whether it did.  clip... are physical pixels, end excluded. */
static E_Boolean IDrawLargerLayer(
                     const T_byte8 *p_data,
                     const T_animationFrame *p_frame,
                     T_sword32 pivotX,
                     T_sword32 pivotY,
                     T_sword32 clipLeft,
                     T_sword32 clipTop,
                     T_sword32 clipRight,
                     T_sword32 clipBottom)
{
    static struct {
        const T_byte8 *p_colors ;       /* of its first row */
        const T_byte8 *p_detail ;
        T_sword32 first, last ;
    } columns[MAX_SCREEN_SIZE_X] ;
    static T_byte8 line[MAX_SCREEN_SIZE_X] ;
    const T_hdTexture *p_hd ;
    T_word16 height, width, level ;
    T_sword32 scale = (T_sword32)G_uiScale * (OVERLAY_VIEW_WIDTH + 2*G_uiMarginX) ;
    T_sword32 left, right, top, bottom, x, y, u, v, run ;
    T_byte8 *p_row ;

    level = HdArtLevel((65536 * OVERLAY_VIEW_WIDTH) / scale) ;
    if (level == 0)
        return FALSE ;
    p_hd = HdArtFindOverlay(p_data, &height, &width) ;
    if (p_hd == NULL)
        return FALSE ;

    left = IOverlayScale(p_frame->xOffset - OVERLAY_VIEW_WIDTH/2, pivotX) ;
    right = IOverlayScale(p_frame->xOffset + width - OVERLAY_VIEW_WIDTH/2, pivotX) ;
    top = IOverlayScale(p_frame->yOffset - OVERLAY_VIEW_HEIGHT, pivotY) ;
    bottom = IOverlayScale(p_frame->yOffset + height - OVERLAY_VIEW_HEIGHT, pivotY) ;
    if (left < clipLeft)
        left = clipLeft ;
    if (right > clipRight)
        right = clipRight ;
    if (top < clipTop)
        top = clipTop ;
    if (bottom > clipBottom)
        bottom = clipBottom ;
    if (right - left > MAX_SCREEN_SIZE_X)
        right = left + MAX_SCREEN_SIZE_X ;

    /* Which column of the copy each column of the screen shows. */
    for (x=left; x<right; x++)  {
        u = IFloorDivide(
                (2*x + 1 - 2*pivotX*G_uiScale) * (OVERLAY_VIEW_WIDTH << level),
                2*scale) +
                ((OVERLAY_VIEW_WIDTH/2 - p_frame->xOffset) << level) ;
        columns[x-left].first = 0 ;
        columns[x-left].last = -1 ;
        if ((u >= 0) && (u < (T_sword32)(width << level)))  {
            const T_hdColumn *p_column = p_hd->p_columns[level] + u ;

            if (p_column->first != HD_EMPTY)  {
                columns[x-left].first = p_column->first ;
                columns[x-left].last = p_column->last ;
                columns[x-left].p_colors =
                        p_hd->p_pixels[level] + p_column->position ;
                columns[x-left].p_detail =
                        HdArtDetail(columns[x-left].p_colors) ;
            }
        }
    }

    for (y=top; y<bottom; y++)  {
        v = IFloorDivide(
                (2*y + 1 - 2*pivotY*G_uiScale) * (OVERLAY_VIEW_WIDTH << level),
                2*scale) +
                ((OVERLAY_VIEW_HEIGHT - p_frame->yOffset) << level) ;
        p_row = (T_byte8 *)GrScreenGet() + y*SCREEN_SIZE_X ;
        run = 0 ;
        /* One column past the end, to finish the last run. */
        for (x=left; x<=right; x++)  {
            T_byte8 color = 0 ;
            T_sword32 at = 0 ;

            if ((x < right) && (v >= columns[x-left].first) &&
                    (v <= columns[x-left].last))  {
                at = v - columns[x-left].first ;
                color = columns[x-left].p_colors[at] ;
            }
            if (color)  {
                line[run++] = color ;
                if (!G_translucencyMode)
                    TrueColorPixel(p_row + x, color,
                            columns[x-left].p_detail ?
                                    columns[x-left].p_detail + 3*at : NULL) ;
            } else if (run)  {
                if (G_translucencyMode)
                    DrawTranslucentAsm(line, p_row + x - run, run) ;
                else
                    memcpy(p_row + x - run, line, run) ;
                run = 0 ;
            }
        }
    }
    return TRUE ;
}

static T_void IDrawLayer(
                  T_word16 left,
                  T_word16 top,
                  T_word16 right,
                  T_word16 bottom,
                  T_sword16 xOffset,
                  T_sword16 yOffset,
                  T_animationFrame *p_frame)
{
    T_byte8 *p_data ;
    T_sword16 x = 0 ;
    T_sword16 y = 0 ;
    T_word16 entry ;
    T_word16 size ;
    T_byte8 *p_screen ;
    /* Pivot of the enlargement, on screen. */
    T_sword32 pivotX = OVERLAY_VIEW_WIDTH/2 + xOffset ;
    T_sword32 pivotY = OVERLAY_VIEW_HEIGHT + yOffset ;
    /* Visible area in physical pixels, end excluded. */
    T_sword32 clipLeft = (T_sword32)left * G_uiScale ;
    T_sword32 clipTop = (T_sword32)top * G_uiScale ;
    T_sword32 clipRight = ((T_sword32)right + 1) * G_uiScale ;
    T_sword32 clipBottom = ((T_sword32)bottom + 1) * G_uiScale ;

    if (p_frame->imageNumber != 255)  {
        p_data = G_images[p_frame->imageNumber] ;

        p_screen = (T_byte8 *)GrScreenGet() ;

        if (p_data && !IDrawLargerLayer(p_data, p_frame, pivotX, pivotY,
                clipLeft, clipTop, clipRight, clipBottom))  {
            entry = *((T_word16 *)p_data) ;
            p_data += 2 ;
            while (entry != 0xFFFF)  {
                if (entry & 0x8000)  {
                    y = p_frame->yOffset + (entry & 0x7fff) ;
                } else {
                    static T_byte8 line[MAX_SCREEN_SIZE_X] ;
                    T_sword32 rowStart, rowEnd ;
                    T_sword32 runStart, runEnd ;
                    T_sword32 dx, dxEnd, dy ;
                    T_word16 i ;
                    T_byte8 *p_dest ;

                    size = *((T_word16 *)p_data) ;
                    p_data += 2 ;
                    x = p_frame->xOffset + entry ;

                    /* Physical rows and columns this run covers. */
                    rowStart = IOverlayScale(y - OVERLAY_VIEW_HEIGHT, pivotY) ;
                    rowEnd = IOverlayScale(y + 1 - OVERLAY_VIEW_HEIGHT, pivotY) ;
                    if (rowStart >= clipBottom)
                        break ;
                    if (rowStart < clipTop)
                        rowStart = clipTop ;
                    if (rowEnd > clipBottom)
                        rowEnd = clipBottom ;

                    runStart = IOverlayScale(x - OVERLAY_VIEW_WIDTH/2, pivotX) ;
                    runEnd = IOverlayScale(x + size - OVERLAY_VIEW_WIDTH/2, pivotX) ;
                    if (runStart < clipLeft)
                        runStart = clipLeft ;
                    if (runEnd > clipRight)
                        runEnd = clipRight ;

                    if ((rowStart < rowEnd) && (runStart < runEnd))  {
                        /* Widen the run once, then draw it on each row. */
                        for (i=0; i<size; i++)  {
                            dx = IOverlayScale(x + i - OVERLAY_VIEW_WIDTH/2, pivotX) ;
                            dxEnd = IOverlayScale(x + i + 1 - OVERLAY_VIEW_WIDTH/2, pivotX) ;
                            if (dx < runStart)
                                dx = runStart ;
                            if (dxEnd > runEnd)
                                dxEnd = runEnd ;
                            for (; dx<dxEnd; dx++)
                                line[dx-runStart] = p_data[i] ;
                        }

                        p_dest = p_screen + rowStart*SCREEN_SIZE_X + runStart ;
                        for (dy=rowStart; dy<rowEnd; dy++, p_dest+=SCREEN_SIZE_X)  {
                            if (G_translucencyMode)  {
                                DrawTranslucentAsm(
                                    line,
                                    p_dest,
                                    runEnd-runStart) ;
                            } else {
                                memcpy(p_dest, line, runEnd-runStart) ;
                            }
                        }
                    }
                    p_data += size ;
                }
                entry = *((T_word16 *)p_data) ;
                p_data += 2 ;
            }
        }
    }
}

T_void OverlaySetTranslucencyMode(E_Boolean mode)
{
    G_translucencyMode = mode ;
}


/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  OVERLAY.C
 *-------------------------------------------------------------------------*/
