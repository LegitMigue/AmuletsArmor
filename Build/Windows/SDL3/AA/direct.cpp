#ifdef __cplusplus
extern "C" {
#endif

#define AA_SDL3_NATIVE_FILE
#include <SDL3/SDL.h>
#include "GENERAL.H"
#include "GRAPHICS.H"
#include "KEYBOARD.H"
#include "MOUSEMOD.H"

extern SDL_Window *G_sdlWindow;
extern SDL_Renderer *G_sdlRenderer;

static T_buttonClick G_mouseButton = 0 ;
static T_word16 G_mouseX = 0 ;
static T_word16 G_mouseY = 0 ;

T_void DirectMouseSet(T_word16 newX, T_word16 newY)
{
    /* In mouselook (relative mode), don't update cursor position from
     * absolute OS coords -- the in-game cursor must stay fixed. */
    if (MouseIsRelativeMode())
        return;

    if (newX > 319)
        newX = 319  ;
    if (newY > 199)
        newY = 199 ;
    G_mouseX = newX ;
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
        G_sdlRenderer, (float)(xPos*G_uiScale), (float)(yPos*G_uiScale), &winX, &winY);
    SDL_WarpMouseInWindow(G_sdlWindow, winX, winY);
    DirectMouseSet(xPos, yPos);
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
