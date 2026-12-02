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
#include <SDL3/SDL.h>
#include "direct.h"
#include "DITALK.H"
#include "GRAPHICS.H"

#define CAP_SPEED_TO_FPS 0 // 70 // 0

static int G_done = FALSE;
SDL_Window *G_sdlWindow = NULL;
SDL_Renderer *G_sdlRenderer = NULL;
static SDL_Texture *G_sdlTexture = NULL;
static unsigned char *G_linearFrameBuffer = NULL;
static Uint32 G_palette32[256];

extern T_void KeyboardUpdate(E_Boolean updateBuffers);
extern T_void game_main(T_word16 argc, char *argv[]);

void SleepMS(T_word32 aMS)
{
    SDL_Delay(aMS);
}

void WindowsUpdateMouse(void)
{
    float winX, winY, logX, logY;
    int flags = 0;
    SDL_MouseButtonFlags state;

    SDL_PumpEvents();
    state = SDL_GetMouseState(&winX, &winY);
    SDL_RenderCoordinatesFromWindow(G_sdlRenderer, winX, winY, &logX, &logY);

    if (logX < 0) logX = 0;
    if (logX > SCREEN_SIZE_X - 1) logX = SCREEN_SIZE_X - 1;
    if (logY < 0) logY = 0;
    if (logY > SCREEN_SIZE_Y - 1) logY = SCREEN_SIZE_Y - 1;

    DirectMouseSet((T_word16)logX, (T_word16)logY);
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

    /* Fase 2: render 3D interno a mas de 320x200 (misma proporcion 4:3 por
     * ahora; panoramico y FOV ajustable quedan para un siguiente paso).
     * Debe llamarse antes de crear la ventana/textura y antes de
     * game_main(), que es quien llama a ViewInitialize(). */
    GraphicsSetScreenSize(640, 400);

    G_sdlWindow = SDL_CreateWindow(
        "Amulets & Armor",
        SCREEN_SIZE_X * 3,
        SCREEN_SIZE_Y * 3,
        SDL_WINDOW_RESIZABLE);
    if (G_sdlWindow == NULL) {
        printf("Could not create window: %s\n", SDL_GetError());
        return 1;
    }

    G_sdlRenderer = SDL_CreateRenderer(G_sdlWindow, NULL);
    if (G_sdlRenderer == NULL) {
        printf("Could not create renderer: %s\n", SDL_GetError());
        return 1;
    }
    SDL_SetRenderVSync(G_sdlRenderer, 1);
    /* Crisp pixel-art scaling: always scale 320x200 by an integer factor and
     * letterbox the remainder, rather than a blurry fractional stretch. */
    SDL_SetRenderLogicalPresentation(
        G_sdlRenderer, SCREEN_SIZE_X, SCREEN_SIZE_Y, SDL_LOGICAL_PRESENTATION_INTEGER_SCALE);

    G_sdlTexture = SDL_CreateTexture(
        G_sdlRenderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING,
        SCREEN_SIZE_X, SCREEN_SIZE_Y);
    if (G_sdlTexture == NULL) {
        printf("Could not create texture: %s\n", SDL_GetError());
        return 1;
    }
    SDL_SetTextureScaleMode(G_sdlTexture, SDL_SCALEMODE_NEAREST);

    G_linearFrameBuffer = (unsigned char *)malloc(SCREEN_SIZE_X * SCREEN_SIZE_Y);
    if (G_linearFrameBuffer == NULL) {
        printf("Could not allocate linear framebuffer\n");
        return 1;
    }
    GRAPHICS_ACTUAL_SCREEN = (void *)G_linearFrameBuffer;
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
