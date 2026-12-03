/*-------------------------------------------------------------------------*
 * File:  DIFFUI.C
 *-------------------------------------------------------------------------*/
/**
 * The difficulty is chosen in town, before setting out, with two arrows in
 * the title bar.  It is the same setting the escape menu changes.
 *
 * @addtogroup DIFFUI
 * @brief Difficulty choice in town
 * @{
 *
 *<!-----------------------------------------------------------------------*/
#include <stdio.h>
#include "CONFIG.H"
#include "DIFFIC.H"
#include "DIFFUI.H"
#include "GRAPHICS.H"
#include "MESSAGE.H"
#include "RESOURCE.H"
#include "TOWNUI.H"

/* In the 320x200 of the interface, left of the title. */
#define LESS_LEFT       7
#define LESS_RIGHT      14
#define NAME_LEFT       15
#define NAME_RIGHT      68
#define MORE_LEFT       69
#define MORE_RIGHT      76
#define BOX_TOP         6
#define BOX_BOTTOM      14

/* Colours of the game's palette. */
#define SHADE_BOX       69
#define SHADE_ARROW     66
#define SHADE_EDGE      74
#define INK             31
#define INK_DIM         21
#define INK_HARDER      32
#define INK_TORMENT     41
#define INK_SHADOW      0

static T_resourceFile G_fontFile ;
static T_resource G_fontResource ;
static T_bitfont *G_p_font = NULL ;

static T_void IBox(
                  T_word16 left,
                  T_word16 right,
                  T_color fill,
                  const char *p_text,
                  T_color color)
{
    const char *p ;
    T_word16 width = 0 ;
    T_word16 x = (T_word16)(left + 1) ;

    for (p = p_text; *p; p++)
        width = (T_word16)(width + G_p_font->widths[(T_byte8)*p]) ;
    if (width < right - left)
        x = (T_word16)(left + (right - left - width + 1) / 2) ;

    GrDrawRectangle(left, BOX_TOP, right, BOX_BOTTOM, fill) ;
    GrDrawFrame(left, BOX_TOP, right, BOX_BOTTOM, SHADE_EDGE) ;
    GrSetBitFont(G_p_font) ;
    GrSetCursorPosition(x, BOX_TOP + 1) ;
    GrDrawShadowedText((T_byte8 *)p_text, color, INK_SHADOW) ;
}

static T_void ISayWhatItDoes(T_void)
{
    MessagePrintf("^007%s", DifficultySummary((T_word16)DifficultyGet())) ;
}

static T_void IChoose(T_word16 level)
{
    char value[10] ;

    DifficultySet(level) ;
    sprintf(value, "%d", (int)level) ;
    INIFilePut(ConfigGetINIFile(), "options", "difficulty", value) ;
    /* Written at once, as the escape menu does. */
    ConfigClose() ;
    ConfigOpen() ;
    ISayWhatItDoes() ;
}

static T_void ISayWhyShut(T_void)
{
    if (DifficultyHighestOpen() < DIFFICULTY_TORMENT_1)
        MessageAdd("^005Torment opens after the seventh quest.") ;
    else
        MessagePrintf("^005Finish a mission on %s to open more.",
                DifficultyName(DifficultyHighestOpen())) ;
}

T_void DifficultyUITownStart(T_word32 formNum)
{
    TownUIStart(formNum) ;
    DifficultyKeepOpen() ;
    G_fontFile = ResourceOpen("sample.res") ;
    G_fontResource = ResourceFind(G_fontFile, "FontTiny") ;
    G_p_font = ResourceLock(G_fontResource) ;
}

T_void DifficultyUITownEnd(T_void)
{
    ResourceUnlock(G_fontResource) ;
    ResourceUnfind(G_fontResource) ;
    ResourceClose(G_fontFile) ;
    G_p_font = NULL ;
    TownUIEnd() ;
}

T_void DifficultyUITownUpdate(T_void)
{
    T_word16 level = (T_word16)DifficultyGet() ;

    TownUIUpdate() ;
    GrScreenSet(GRAPHICS_ACTUAL_SCREEN) ;
    MouseHide() ;
    IBox(LESS_LEFT, LESS_RIGHT, SHADE_ARROW, "<",
            (level > DIFFICULTY_NORMAL) ? INK : INK_DIM) ;
    IBox(NAME_LEFT, NAME_RIGHT, SHADE_BOX, DifficultyName(level),
            (level >= DIFFICULTY_TORMENT_1) ? INK_TORMENT :
            ((level > DIFFICULTY_NORMAL) ? INK_HARDER : INK)) ;
    IBox(MORE_LEFT, MORE_RIGHT, SHADE_ARROW, ">",
            (level < DifficultyHighestOpen()) ? INK : INK_DIM) ;
    MouseShow() ;
}

/* The town screens are told of a press once, and of nothing else. */
T_void DifficultyUITownHandleMouse(
           E_mouseEvent event,
           T_word16 x,
           T_word16 y,
           T_buttonClick buttons)
{
    T_word16 level = (T_word16)DifficultyGet() ;

    if ((event != MOUSE_EVENT_START) || !(buttons & MOUSE_BUTTON_LEFT) ||
            (y < BOX_TOP) || (y > BOX_BOTTOM))
        return ;

    if ((x >= LESS_LEFT) && (x <= LESS_RIGHT)) {
        if (level > DIFFICULTY_NORMAL)
            IChoose((T_word16)(level - 1)) ;
    } else if ((x >= MORE_LEFT) && (x <= MORE_RIGHT)) {
        if (level < DifficultyHighestOpen())
            IChoose((T_word16)(level + 1)) ;
        else if (level + 1 < DIFFICULTY_COUNT)
            ISayWhyShut() ;
    } else if ((x >= NAME_LEFT) && (x <= NAME_RIGHT)) {
        ISayWhatItDoes() ;
    }
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  DIFFUI.C
 *-------------------------------------------------------------------------*/
