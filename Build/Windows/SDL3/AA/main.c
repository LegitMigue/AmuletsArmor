/*-------------------------------------------------------------------------*
 * File:  main.c (SDL3 platform layer)
 *-------------------------------------------------------------------------*
 * Replaces the SDL 1.2 window/input/render glue (see
 * Build/Windows/VC2013/AA/main.c) with SDL3: resizable window, fullscreen
 * toggle, crisp integer-scaled rendering, vsync and relative mouse via
 * SDL_RenderCoordinatesFromWindow/ToWindow. The engine renders into an
 * 8-bit indexed buffer (GRAPHICS_ACTUAL_SCREEN) whose size is set here via
 * GraphicsSetScreenSize(); this file is the only place that knows about the
 * real window and does the palette lookup each frame.
 *-------------------------------------------------------------------------*/
#define SDL_MAIN_HANDLED
#define AA_SDL3_NATIVE_FILE
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <SDL3/SDL.h>
#include "direct.h"
#include "DITALK.H"
#include "GRAPHICS.H"

extern T_word16 BannerGetMouseMargin(T_void);
extern T_void ViewResize(T_void);

#define CAP_SPEED_TO_FPS 0 // 70 // 0

static int G_done = FALSE;
SDL_Window *G_sdlWindow = NULL;
SDL_Renderer *G_sdlRenderer = NULL;
static SDL_Texture *G_sdlTexture = NULL;
static unsigned char *G_linearFrameBuffer = NULL;
static Uint32 G_palette32[256];

/* Height of the picture in square pixels: SCREEN_SIZE_Y, or 6/5 of it for
   the tall pixels of 320x200 on a 4:3 monitor.  Also used by direct.cpp. */
int G_aaDisplayHeight = 400;

/* F11 toggles between the two logical-presentation modes: nitido
 * (SDL_LOGICAL_PRESENTATION_INTEGER_SCALE, crisp pixel-art, but with
 * letterbox bars on both axes when the window/monitor isn't an exact
 * integer multiple of SCREEN_SIZE_X/Y) and panoramico
 * (SDL_LOGICAL_PRESENTATION_LETTERBOX, fills the screen much more by
 * scaling by a non-integer factor on one axis, at the cost of a slightly
 * less crisp image). */
static int G_wideMode = FALSE;

static void ISetScaleMode(int wide)
{
    G_wideMode = wide;
    SDL_SetRenderLogicalPresentation(
        G_sdlRenderer, SCREEN_SIZE_X, G_aaDisplayHeight,
        wide ? SDL_LOGICAL_PRESENTATION_LETTERBOX : SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
    SDL_SetTextureScaleMode(G_sdlTexture, wide ? SDL_SCALEMODE_LINEAR : SDL_SCALEMODE_NEAREST);
}

extern T_void KeyboardUpdate(E_Boolean updateBuffers);
extern T_void game_main(T_word16 argc, char *argv[]);

void SleepMS(T_word32 aMS)
{
    SDL_Delay(aMS);
}

/* SDL's own window-to-render coordinate helpers (SDL_RenderCoordinatesFromWindow,
 * SDL_ConvertEventToRenderCoordinates) were tried first, but both proved
 * unreliable with SDL_LOGICAL_PRESENTATION_INTEGER_SCALE once the window goes
 * fullscreen (the mouse cursor visibly drifts from the real OS cursor). So
 * instead we replicate the INTEGER_SCALE math ourselves: compute the actual
 * integer scale and letterbox offset from the render output's pixel size,
 * and invert it by hand. This only depends on SDL_GetRenderOutputSize,
 * which is not known to have the same issue. */
static void IWindowToLogical(float winX, float winY, float *p_logX, float *p_logY)
{
    int outW, outH;
    float scale;
    float offX, offY;
    float logX, logY;
    int margin;

    SDL_GetRenderOutputSize(G_sdlRenderer, &outW, &outH);

    if (G_wideMode) {
        /* LETTERBOX: fit to the largest dimension, non-integer scale. */
        scale = (float)outW / SCREEN_SIZE_X;
        if (((float)outH / G_aaDisplayHeight) < scale)
            scale = (float)outH / G_aaDisplayHeight;
    } else {
        /* INTEGER_SCALE: floor to a whole multiple. */
        int iscale = outW / SCREEN_SIZE_X;
        if ((outH / G_aaDisplayHeight) < iscale)
            iscale = outH / G_aaDisplayHeight;
        if (iscale < 1)
            iscale = 1;
        scale = (float)iscale;
    }

    offX = (outW - scale * SCREEN_SIZE_X) / 2.0f;
    offY = (outH - scale * G_aaDisplayHeight) / 2.0f;

    /* (winX, winY) -> physical SCREEN_SIZE_X/Y space -> fixed 320x200
     * logical UI space (divide out G_uiScale). */
    logX = ((winX - offX) / scale) / G_uiScale - G_uiMarginX;
    logY = ((winY - offY) / scale) * SCREEN_SIZE_Y / G_aaDisplayHeight / G_uiScale;

    /* While playing, the pointer may also go into the widescreen margins. */
    margin = BannerGetMouseMargin();
    if (logX < -margin) logX = (float)-margin;
    if (logX > 320 - 1 + margin) logX = (float)(320 - 1 + margin);
    if (logY < 0) logY = 0;
    if (logY > 200 - 1) logY = 200 - 1;

    *p_logX = logX;
    *p_logY = logY;
}

void WindowsUpdateMouse(void)
{
    float winX, winY, logX, logY;
    int flags = 0;
    SDL_MouseButtonFlags state;

    SDL_PumpEvents();
    state = SDL_GetMouseState(&winX, &winY);
    IWindowToLogical(winX, winY, &logX, &logY);

    DirectMouseSet((T_sword16)floorf(logX), (T_word16)logY);
    if (state & SDL_BUTTON_LMASK)
        flags |= MOUSE_BUTTON_LEFT;
    if (state & SDL_BUTTON_RMASK)
        flags |= MOUSE_BUTTON_RIGHT;
    if (state & SDL_BUTTON_MMASK)
        flags |= MOUSE_BUTTON_MIDDLE;
    DirectMouseSetButton(flags);
}

static void IToggleFullscreen(void)
{
    SDL_WindowFlags flags = SDL_GetWindowFlags(G_sdlWindow);
    SDL_SetWindowFullscreen(G_sdlWindow, (flags & SDL_WINDOW_FULLSCREEN) ? false : true);
}

void WindowsUpdateEvents(void)
{
    SDL_Event event;
    static int altPressed = FALSE;

    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_QUIT:
                G_done = TRUE;
                exit(0);
                break;
            case SDL_EVENT_KEY_DOWN:
                if ((event.key.scancode == SDL_SCANCODE_LALT) || (event.key.scancode == SDL_SCANCODE_RALT)) {
                    altPressed = TRUE;
                } else if ((event.key.scancode == SDL_SCANCODE_RETURN) && (altPressed)) {
                    /* ALT-Enter toggles full screen, same as the SDL 1.2 build. */
                    IToggleFullscreen();
                } else if (event.key.scancode == SDL_SCANCODE_F11) {
                    /* F11 toggles nitido (integer scale) vs panoramico
                     * (letterbox, fills more of the screen). */
                    ISetScaleMode(!G_wideMode);
                }
                break;
            case SDL_EVENT_KEY_UP:
                if ((event.key.scancode == SDL_SCANCODE_LALT) || (event.key.scancode == SDL_SCANCODE_RALT)) {
                    altPressed = FALSE;
                }
                break;
        }
    }
}

void WindowsUpdate(char *p_screen, unsigned char *palette)
{
    void *pixels;
    int pitch;
    unsigned char *src = (unsigned char *)p_screen;
    int x, y;
    int i;
    T_word32 tick;
#if CAP_SPEED_TO_FPS
    static T_word32 lastTick = 0xFFFFEEEE;
#endif

    tick = (T_word32)SDL_GetTicks();
#if CAP_SPEED_TO_FPS
    if ((tick - lastTick) < (1000 / CAP_SPEED_TO_FPS)) {
        SleepMS((1000 / CAP_SPEED_TO_FPS) - (tick - lastTick));
    }
    lastTick = tick;
#endif

    /* Palette is 6-bit-per-channel VGA values; expand to 8-bit RGBA. */
    for (i = 0; i < 256; i++) {
        unsigned char r = ((unsigned int)(*(palette++)) & 0x3F) << 2;
        unsigned char g = ((unsigned int)(*(palette++)) & 0x3F) << 2;
        unsigned char b = ((unsigned int)(*(palette++)) & 0x3F) << 2;
        G_palette32[i] = (0xFFu << 24) | ((Uint32)b << 16) | ((Uint32)g << 8) | (Uint32)r;
    }

    if (SDL_LockTexture(G_sdlTexture, NULL, &pixels, &pitch)) {
        for (y = 0; y < SCREEN_SIZE_Y; y++) {
            Uint32 *dstLine = (Uint32 *)((unsigned char *)pixels + y * pitch);
            const unsigned char *srcLine = src + y * SCREEN_SIZE_X;
            for (x = 0; x < SCREEN_SIZE_X; x++)
                dstLine[x] = G_palette32[srcLine[x]];
        }
        SDL_UnlockTexture(G_sdlTexture);
    }

    SDL_RenderClear(G_sdlRenderer);
    SDL_RenderTexture(G_sdlRenderer, G_sdlTexture, NULL, NULL);
    SDL_RenderPresent(G_sdlRenderer);

    WindowsUpdateEvents();
    WindowsUpdateMouse();
    KeyboardUpdate(TRUE);
}

/* The frame buffer is sized before the game loads its configuration, so the
 * [video] settings that shape it are read from config.ini here. */
static int IReadVideoSetting(const char *p_format, int value)
{
    FILE *fp = fopen("config.ini", "r");
    char line[256];

    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) != NULL)
            sscanf(line, p_format, &value);
        fclose(fp);
    }
    return value;
}

/* Logical pixels to add on each side of the 320x200 HUD so the picture has
 * the shape of the display.  rows is the height of the picture in square
 * pixels: 200, or 240 with the original proportions. */
static int IWidescreenMargin(int rows)
{
    const SDL_DisplayMode *p_mode;
    int margin;

    if (!IReadVideoSetting(" widescreen = %d", 1))
        return 0;
    p_mode = SDL_GetDesktopDisplayMode(SDL_GetPrimaryDisplay());
    if ((p_mode == NULL) || (p_mode->h <= 0))
        return 0;

    margin = ((rows * p_mode->w + p_mode->h / 2) / p_mode->h - 320) / 2;
    if (margin < 0)
        margin = 0;
    if (margin > 80)
        margin = 80;
    return margin;
}

/* Reads the shape of the picture and returns the physical screen width. */
static int IReadScreenShape(void)
{
    int rows = IReadVideoSetting(" originalaspect = %d", 0) ? 240 : 200;

    G_aaDisplayHeight = rows * 2;
    return (320 + 2 * IWidescreenMargin(rows)) * 2;
}

static int ICreateTexture(void)
{
    G_sdlTexture = SDL_CreateTexture(
        G_sdlRenderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING,
        SCREEN_SIZE_X, SCREEN_SIZE_Y);
    if (G_sdlTexture == NULL) {
        printf("Could not create texture: %s\n", SDL_GetError());
        return FALSE;
    }
    return TRUE;
}

/* Applies the [video] settings of config.ini to the running game. */
void PlatformApplyVideoSettings(void)
{
    int oldHeight = G_aaDisplayHeight;
    int width = IReadScreenShape();
    SDL_WindowFlags flags;

    if ((width == SCREEN_SIZE_X) && (G_aaDisplayHeight == oldHeight))
        return;

    if (width != SCREEN_SIZE_X) {
        GraphicsResizeScreen((T_word16)width);
        ViewResize();
        SDL_DestroyTexture(G_sdlTexture);
        if (!ICreateTexture())
            exit(1);
    }
    ISetScaleMode(G_wideMode);

    flags = SDL_GetWindowFlags(G_sdlWindow);
    if (!(flags & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED)))
        SDL_SetWindowSize(G_sdlWindow, SCREEN_SIZE_X * 2, G_aaDisplayHeight * 2);
}

int main(int argc, char *argv[])
{
    int x, y;
    unsigned char *pixels;

    SDL_SetMainReady();

    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
        printf("Could not initialize SDL: %s\n", SDL_GetError());
        return 1;
    }
    atexit(SDL_Quit);

    /* Fase 2: render 3D interno a mas de 320x200, con el ancho ajustado a
     * la forma de la pantalla.
     * Debe llamarse antes de crear la ventana/textura y antes de
     * game_main(), que es quien llama a ViewInitialize(). */
    GraphicsSetScreenSize((T_word16)IReadScreenShape(), 400);

    /* Open at a fixed, reasonable size (2x the physical SCREEN_SIZE_X/Y,
     * an exact integer multiple so SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
     * fills it exactly) -- SCREEN_SIZE_X/Y is already the full internal
     * resolution now (see GraphicsSetScreenSize above), not the original
     * 320x200, so multiplying it further would make the window bigger
     * than most monitors. */
    G_sdlWindow = SDL_CreateWindow(
        "Amulets & Armor",
        SCREEN_SIZE_X * 2,
        G_aaDisplayHeight * 2,
        SDL_WINDOW_RESIZABLE);
    if (G_sdlWindow == NULL) {
        printf("Could not create window: %s\n", SDL_GetError());
        return 1;
    }

    /* The game draws its own cursor (see MOUSEMOD.C); hide the OS one so
     * there is only ever a single, correctly-positioned pointer on screen. */
    SDL_HideCursor();

    G_sdlRenderer = SDL_CreateRenderer(G_sdlWindow, NULL);
    if (G_sdlRenderer == NULL) {
        printf("Could not create renderer: %s\n", SDL_GetError());
        return 1;
    }
    SDL_SetRenderVSync(G_sdlRenderer, 1);

    if (!ICreateTexture())
        return 1;
    /* Crisp pixel-art scaling by default (nitido): always scale 320x200 by
     * an integer factor and letterbox the remainder, rather than a blurry
     * fractional stretch. F11 toggles to panoramico (see ISetScaleMode). */
    ISetScaleMode(FALSE);

    /* Room for the widest screen: the options menu can change the shape. */
    G_linearFrameBuffer = (unsigned char *)calloc(MAX_SCREEN_SIZE_X, SCREEN_SIZE_Y);
    if (G_linearFrameBuffer == NULL) {
        printf("Could not allocate linear framebuffer\n");
        return 1;
    }
    GRAPHICS_ACTUAL_SCREEN = (void *)(G_linearFrameBuffer + G_uiMarginX * G_uiScale);
    pixels = G_linearFrameBuffer;
    for (y = 0; y < SCREEN_SIZE_Y; y++) {
        for (x = 0; x < SCREEN_SIZE_X; x++, pixels++) {
            if ((x == 0) || (x == SCREEN_SIZE_X - 1) || (y == 0) || (y == SCREEN_SIZE_Y - 1))
                *pixels = 255;
            else
                *pixels = 0;
        }
    }

    game_main((T_word16)argc, argv);

    return 0;
}
