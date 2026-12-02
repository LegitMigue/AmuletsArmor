#ifdef __cplusplus
extern "C" {
#endif

#define AA_SDL3_NATIVE_FILE
#include <SDL3/SDL.h>
#include "GENERAL.H"
#include "GRAPHICS.H"
#include "KEYBOARD.H"
#include "MOUSEMOD.H"

extern T_word16 BannerGetMouseMargin(T_void);

extern SDL_Window *G_sdlWindow;
extern SDL_Renderer *G_sdlRenderer;
extern int G_aaDisplayHeight;

static T_buttonClick G_mouseButton = 0 ;
static T_word16 G_mouseX = 0 ;
static T_word16 G_mouseY = 0 ;

T_void DirectMouseSet(T_sword16 newX, T_word16 newY)
{
    T_sword16 margin ;

    /* In mouselook (relative mode), don't update cursor position from
     * absolute OS coords -- the in-game cursor must stay fixed. */
    if (MouseIsRelativeMode())
        return;

    margin = (T_sword16)BannerGetMouseMargin() ;
    if (newX < -margin)
        newX = -margin ;
    if (newX > 319 + margin)
        newX = 319 + margin ;
    if (newY > 199)
        newY = 199 ;
    /* The engine passes x around unsigned; the left margin wraps. */
    G_mouseX = (T_word16)newX ;
    G_mouseY = newY ;
}

void OutsideMouseDriverGet(T_word16 *xPos, T_word16 *yPos)
{
    *xPos = G_mouseX ;
    *yPos = G_mouseY ;
}

void OutsideMouseDriverSet(T_word16 xPos, T_word16 yPos)
{
    float winX, winY;

    /* xPos/yPos are in the engine's fixed 320x200 logical UI space; scale
     * up to the renderer's logical presentation space (SCREEN_SIZE_X/Y,
     * physical) before converting to real window coordinates and warping
     * the OS cursor (the window can be any size -- resizable, fullscreen,
     * any monitor DPI). */
    SDL_RenderCoordinatesToWindow(
        G_sdlRenderer, (float)(((T_sword16)xPos+G_uiMarginX)*G_uiScale), (float)(yPos*G_uiScale) * G_aaDisplayHeight / SCREEN_SIZE_Y,
        &winX, &winY);
    SDL_WarpMouseInWindow(G_sdlWindow, winX, winY);
    DirectMouseSet((T_sword16)xPos, yPos);
}

/* Window pixels moved in mouselook that have not been reported yet. */
static float G_relativeX = 0 ;
static float G_relativeY = 0 ;

/* Mouselook: SDL's relative mode hides and holds the system pointer and
   reports how far the mouse moves. */
void OutsideMouseDriverSetRelative(int on)
{
    SDL_SetWindowRelativeMouseMode(G_sdlWindow, on ? true : false) ;
    SDL_GetRelativeMouseState(NULL, NULL) ;
    G_relativeX = 0 ;
    G_relativeY = 0 ;
}

/* Movement since the last call, in units of two window pixels (one 320x200
   pixel at the default window size).  Fractions are kept for later, so slow
   movements are not lost. */
void OutsideMouseDriverGetRelative(T_sword16 *deltaX, T_sword16 *deltaY)
{
    float x = 0 ;
    float y = 0 ;

    SDL_GetRelativeMouseState(&x, &y) ;
    G_relativeX += x / 2.0f ;
    G_relativeY += y / 2.0f ;

    *deltaX = (T_sword16)G_relativeX ;
    *deltaY = (T_sword16)G_relativeY ;
    G_relativeX -= *deltaX ;
    G_relativeY -= *deltaY ;
}

T_void DirectMouseSetButton(T_buttonClick click)
{
    G_mouseButton = click ;
}

T_buttonClick DirectMouseGetButton(T_void)
{
    return G_mouseButton ;
}

#ifdef __cplusplus
}
#endif
