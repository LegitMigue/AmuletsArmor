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
#include "TRUECOL.H"

extern T_word16 BannerGetMouseMargin(T_void);
extern T_void ViewResize(T_void);

#define CAP_SPEED_TO_FPS 0 // 70 // 0

static int G_done = FALSE;
SDL_Window *G_sdlWindow = NULL;
SDL_Renderer *G_sdlRenderer = NULL;
static SDL_Texture *G_sdlTexture = NULL;
static unsigned char *G_linearFrameBuffer = NULL;
/* The frame enlarged by whole factors, from which the window is filled. */
static SDL_Texture *G_sdlScaled = NULL;
static int G_scaledW = 0;
static int G_scaledH = 0;
static int G_fullscreen = FALSE;
static Uint32 G_palette32[256];

/* Height of the picture in square pixels: SCREEN_SIZE_Y, or 6/5 of it for
   the tall pixels of 320x200 on a 4:3 monitor.  Also used by direct.cpp. */
int G_aaDisplayHeight = 400;
/* Rows rendered per row of the 320x200 interface. */
static int G_viewScale = 2;

/* F11 toggles between the two logical-presentation modes: nitido
 * (SDL_LOGICAL_PRESENTATION_INTEGER_SCALE, whole multiples only, with black
 * bars around) and panoramico (SDL_LOGICAL_PRESENTATION_LETTERBOX, as large
 * as the window allows).  IPresent() keeps pixels sharp in both. */
static int G_wideMode = FALSE;

/* Whole multiples are impossible when the picture is rendered larger than
 * the window, so it is then reduced to fit, as in the other mode. */
static int IFillsWindow(void)
{
    int outW = 0, outH = 0;

    SDL_GetRenderOutputSize(G_sdlRenderer, &outW, &outH);
    return G_wideMode || (outW < SCREEN_SIZE_X) || (outH < G_aaDisplayHeight);
}

static void IApplyPresentation(void)
{
    SDL_SetRenderLogicalPresentation(
        G_sdlRenderer, SCREEN_SIZE_X, G_aaDisplayHeight,
        IFillsWindow() ? SDL_LOGICAL_PRESENTATION_LETTERBOX : SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);
}

static void ISetScaleMode(int wide)
{
    G_wideMode = wide;
    IApplyPresentation();
}

/* The size of a new window: two screen pixels per pixel of the interface. */
static int IWindowWidth(void)
{
    return SCREEN_SIZE_X * 2 / G_viewScale;
}

static int IWindowHeight(void)
{
    return G_aaDisplayHeight * 2 / G_viewScale;
}

/* Full screen and F11 are remembered here.  It is a file of the platform
 * layer's own, so the game's rewrites of config.ini cannot undo them. */
#define DISPLAY_FILE "display.ini"

static void ISaveDisplaySettings(void)
{
    FILE *fp = fopen(DISPLAY_FILE, "w");

    if (fp != NULL) {
        fprintf(fp, "fullscreen = %d\nfill = %d\n", G_fullscreen, G_wideMode);
        fclose(fp);
    }
}

static void ISetFullscreen(int fullscreen)
{
    G_fullscreen = fullscreen;
    SDL_SetWindowFullscreen(G_sdlWindow, fullscreen ? true : false);
}

/* For the options menu. */
int PlatformGetFullscreen(void)
{
    return G_fullscreen;
}

int PlatformGetFillScreen(void)
{
    return G_wideMode;
}

void PlatformSetFullscreen(int fullscreen)
{
    ISetFullscreen(fullscreen ? TRUE : FALSE);
    ISaveDisplaySettings();
}

void PlatformSetFillScreen(int fill)
{
    ISetScaleMode(fill ? TRUE : FALSE);
    ISaveDisplaySettings();
}

/* Draws the frame in two steps: enlarged by whole factors without smoothing,
 * then reduced to the window with smoothing.  Pixels stay sharp and evenly
 * sized even when the final scale is not a whole number. */
static void IPresent(void)
{
    int outW, outH, factorX, factorY;
    float scale, scaleX;

    IApplyPresentation();    /* the window may have changed size */
    SDL_GetRenderOutputSize(G_sdlRenderer, &outW, &outH);
    scale = (float)outW / SCREEN_SIZE_X;
    if (((float)outH / G_aaDisplayHeight) < scale)
        scale = (float)outH / G_aaDisplayHeight;
    if (!IFillsWindow())
        scale = floorf(scale);
    scaleX = scale;

    factorX = (int)ceilf(scaleX);
    factorY = (int)ceilf(scale * G_aaDisplayHeight / SCREEN_SIZE_Y);
    if (factorX < 1) factorX = 1;
    if (factorX > 6) factorX = 6;
    if (factorY < 1) factorY = 1;
    if (factorY > 6) factorY = 6;

    if ((G_sdlScaled == NULL) || (G_scaledW != SCREEN_SIZE_X * factorX) ||
            (G_scaledH != SCREEN_SIZE_Y * factorY)) {
        if (G_sdlScaled != NULL)
            SDL_DestroyTexture(G_sdlScaled);
        G_scaledW = SCREEN_SIZE_X * factorX;
        G_scaledH = SCREEN_SIZE_Y * factorY;
        G_sdlScaled = SDL_CreateTexture(
            G_sdlRenderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET,
            G_scaledW, G_scaledH);
        if (G_sdlScaled != NULL)
            SDL_SetTextureScaleMode(G_sdlScaled, SDL_SCALEMODE_LINEAR);
    }

    if (G_sdlScaled != NULL) {
        SDL_SetRenderTarget(G_sdlRenderer, G_sdlScaled);
        SDL_RenderTexture(G_sdlRenderer, G_sdlTexture, NULL, NULL);
        SDL_SetRenderTarget(G_sdlRenderer, NULL);
    }

    SDL_RenderClear(G_sdlRenderer);
    SDL_RenderTexture(G_sdlRenderer,
        (G_sdlScaled != NULL) ? G_sdlScaled : G_sdlTexture, NULL, NULL);
    SDL_RenderPresent(G_sdlRenderer);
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

    if (IFillsWindow()) {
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
                    PlatformSetFullscreen(!G_fullscreen);
                } else if (event.key.scancode == SDL_SCANCODE_F11) {
                    /* F11 toggles nitido (integer scale) vs panoramico
                     * (letterbox, fills more of the screen). */
                    PlatformSetFillScreen(!G_wideMode);
                }
                break;
            case SDL_EVENT_WINDOW_ENTER_FULLSCREEN:
            case SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:
                /* Also when the system changes it, not just ALT-Enter. */
                G_fullscreen = (event.type == SDL_EVENT_WINDOW_ENTER_FULLSCREEN);
                ISaveDisplaySettings();
                break;
            case SDL_EVENT_KEY_UP:
                if ((event.key.scancode == SDL_SCANCODE_LALT) || (event.key.scancode == SDL_SCANCODE_RALT)) {
                    altPressed = FALSE;
                }
                break;
        }
    }
}

/* Every ten seconds, writes the picture size and frames per second. */
static void IReportSpeed(void)
{
    static Uint64 since = 0;
    static int frames = 0;
    Uint64 now = SDL_GetTicks();

    frames++;
    if (since == 0)
        since = now;
    if (now - since >= 10000) {
        printf("video %dx%d: %.1f fps\n", SCREEN_SIZE_X, SCREEN_SIZE_Y,
               frames * 1000.0 / (double)(now - since));
        fflush(stdout);
        since = now;
        frames = 0;
    }
}

void WindowsUpdate(char *p_screen, unsigned char *palette)
{
    void *pixels;
    int pitch;
    unsigned char *src = (unsigned char *)p_screen;
    const unsigned char *p_colors = palette;    /* the loop below moves it */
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
        int lit = TrueColorPrepare((const T_byte8 *)src, (const T_byte8 *)p_colors);
        for (y = 0; y < SCREEN_SIZE_Y; y++) {
            Uint32 *dstLine = (Uint32 *)((unsigned char *)pixels + y * pitch);
            const unsigned char *srcLine = src + y * SCREEN_SIZE_X;
            if (lit) {
                TrueColorLine((T_word32 *)dstLine, (const T_byte8 *)src, y,
                              (const T_word32 *)G_palette32);
            } else {
                for (x = 0; x < SCREEN_SIZE_X; x++)
                    dstLine[x] = G_palette32[srcLine[x]];
            }
        }
        SDL_UnlockTexture(G_sdlTexture);
    }

    IPresent();
    IReportSpeed();

    WindowsUpdateEvents();
    WindowsUpdateMouse();
    KeyboardUpdate(TRUE);
}

/* Returns the number in a "name = number" line of a settings file. */
static int IReadSetting(const char *p_file, const char *p_format, int value)
{
    FILE *fp = fopen(p_file, "r");
    char line[256];

    if (fp != NULL) {
        while (fgets(line, sizeof(line), fp) != NULL)
            sscanf(line, p_format, &value);
        fclose(fp);
    }
    return value;
}

/* The frame buffer is sized before the game loads its configuration, so the
 * [video] settings that shape it are read from config.ini here. */
static int IReadVideoSetting(const char *p_format, int value)
{
    return IReadSetting("config.ini", p_format, value);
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

/* Reads the size and shape of the picture; returns the physical screen
 * width and leaves the height in *p_height. */
static int IReadScreenShape(int *p_height)
{
    int rows = IReadVideoSetting(" originalaspect = %d", 0) ? 240 : 200;

    G_viewScale = IReadVideoSetting(" viewscale = %d", 2);
    if (G_viewScale < 2)
        G_viewScale = 2;
    if (G_viewScale > 5)
        G_viewScale = 5;

    G_aaDisplayHeight = rows * G_viewScale;
    *p_height = 200 * G_viewScale;
    return (320 + 2 * IWidescreenMargin(rows)) * G_viewScale;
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
    SDL_SetTextureScaleMode(G_sdlTexture, SDL_SCALEMODE_NEAREST);
    return TRUE;
}

/* Applies the [video] settings of config.ini to the running game. */
void PlatformApplyVideoSettings(void)
{
    int oldDisplayHeight = G_aaDisplayHeight;
    int height;
    int width = IReadScreenShape(&height);
    SDL_WindowFlags flags;

    if ((width == SCREEN_SIZE_X) && (height == SCREEN_SIZE_Y) &&
            (G_aaDisplayHeight == oldDisplayHeight))
        return;

    if ((width != SCREEN_SIZE_X) || (height != SCREEN_SIZE_Y)) {
        GraphicsResizeScreen((T_word16)width, (T_word16)height);
        ViewResize();
        SDL_DestroyTexture(G_sdlTexture);
        if (!ICreateTexture())
            exit(1);
    }
    ISetScaleMode(G_wideMode);

    flags = SDL_GetWindowFlags(G_sdlWindow);
    if (!(flags & (SDL_WINDOW_FULLSCREEN | SDL_WINDOW_MAXIMIZED)))
        SDL_SetWindowSize(G_sdlWindow, IWindowWidth(), IWindowHeight());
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
    {
        int height;
        int width = IReadScreenShape(&height);

        GraphicsSetScreenSize((T_word16)width, (T_word16)height);
    }

    /* Open at a fixed, reasonable size (2x the physical SCREEN_SIZE_X/Y,
     * an exact integer multiple so SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
     * fills it exactly) -- SCREEN_SIZE_X/Y is already the full internal
     * resolution now (see GraphicsSetScreenSize above), not the original
     * 320x200, so multiplying it further would make the window bigger
     * than most monitors. */
    G_sdlWindow = SDL_CreateWindow(
        "Amulets & Armor",
        IWindowWidth(),
        IWindowHeight(),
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
    /* As it was left; the first time, a window with whole multiples. */
    ISetScaleMode(IReadSetting(DISPLAY_FILE, " fill = %d", 0) != 0);
    if (IReadSetting(DISPLAY_FILE, " fullscreen = %d", 0) != 0)
        ISetFullscreen(TRUE);

    /* Room for the widest screen: the options menu can change the shape. */
    G_linearFrameBuffer = (unsigned char *)calloc(MAX_SCREEN_SIZE_X, MAX_SCREEN_SIZE_Y);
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
