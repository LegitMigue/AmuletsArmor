/*-------------------------------------------------------------------------*
 * File:  SKILLUI.C
 *-------------------------------------------------------------------------*/
/**
 * The screen where skill points are spent: one tab for each branch of the
 * tree, a row for each tier, and arrows in the title to turn to the other
 * trees.  It takes the place of the left panel of the town screens.
 *
 * @addtogroup SKILLUI
 * @brief Skill tree screen
 * @{
 *
 *<!-----------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include "CLIENT.H"
#include "GRAPHICS.H"
#include "HARDFORM.H"
#include "INVENTOR.H"
#include "RESOURCE.H"
#include "SKILLS.H"
#include "SKILLUI.H"
#include "SPELLS.H"
#include "STATS.H"
#include "STORE.H"

/* The panel, in the 320x200 of the interface. */
#define PANEL_LEFT          4
#define PANEL_TOP           3
#define PANEL_RIGHT         208
#define PANEL_BOTTOM        137     /* the messages are below */

#define TITLE_TOP           5
#define TITLE_BOTTOM        16
#define POINTS_TOP          20
#define POINTS_BOTTOM       29
#define TAB_TOP             31
#define TAB_BOTTOM          40
#define TAB_LEFT            7
#define TAB_WIDTH           66
#define TAB_STEP            67
#define TREE_TOP            43
#define TIER_STEP           14
#define BOX_HEIGHT          13
#define BOX_WIDTH           64
#define INFO_TOP            113
#define INFO_BOTTOM         136

#define ARROW_WIDTH         13      /* at each end of the title */
#define TITLE_RIGHT         193

#define CLOSE_LEFT          196     /* the button HARDFORM puts there */
#define CLOSE_RIGHT         206

#define PAGE_PROFICIENCIES  SKILL_TREES     /* after the trees */
#define PAGES               (SKILL_TREES + 1)
#define PROF_ROWS           5
#define PROF_WIDTH          99
#define PROF_STEP           100

#define RESET_LEFT          138
#define RESET_RIGHT         205

#define STORE_BUTTON_LEFT   9
#define STORE_BUTTON_RIGHT  48
#define STORE_BUTTON_TOP    7
#define STORE_BUTTON_BOTTOM 14

/* Colours of the game's palette. */
#define SHADE_PANEL         71
#define SHADE_BOX           69
#define SHADE_BOX_OPEN      66
#define SHADE_BOX_TAKEN     139
#define SHADE_EDGE          74
#define SHADE_EDGE_LIT      32
#define INK                 31
#define INK_DIM             21
#define INK_TITLE           32
#define INK_GOOD            129
#define INK_BAD             41
#define INK_SHADOW          0

static T_resourceFile G_fontFile ;
static T_resource G_fontResource ;
static T_bitfont *G_p_font = NULL ;
static T_word16 G_branch = 0 ;
static T_word16 G_page = 0 ;            /* from the class's own tree on */
static T_sword32 G_pointed = -1 ;       /* the skill under the pointer */
static E_Boolean G_changed = TRUE ;
static const char *G_notice = NULL ;    /* said until the pointer moves on */

static T_void IOpenFont(T_void)
{
    G_fontFile = ResourceOpen("sample.res") ;
    G_fontResource = ResourceFind(G_fontFile, "FontTiny") ;
    G_p_font = ResourceLock(G_fontResource) ;
}

static T_void ICloseFont(T_void)
{
    ResourceUnlock(G_fontResource) ;
    ResourceUnfind(G_fontResource) ;
    ResourceClose(G_fontFile) ;
    G_p_font = NULL ;
}

static T_word16 ITextWidth(const char *p_text)
{
    T_word16 width = 0 ;

    for (; *p_text; p_text++)
        width = (T_word16)(width + G_p_font->widths[(T_byte8)*p_text]) ;
    return width ;
}

static T_void IText(T_word16 x, T_word16 y, const char *p_text, T_color color)
{
    GrSetBitFont(G_p_font) ;
    GrSetCursorPosition(x, y) ;
    GrDrawShadowedText((T_byte8 *)p_text, color, INK_SHADOW) ;
}

static T_void ITextCentred(
                  T_word16 left,
                  T_word16 right,
                  T_word16 y,
                  const char *p_text,
                  T_color color)
{
    T_word16 width = ITextWidth(p_text) ;
    T_word16 x = left ;

    if (width < right - left)
        x = (T_word16)(left + (right - left - width) / 2) ;
    IText(x, y, p_text, color) ;
}

static T_void IBox(
                  T_word16 left,
                  T_word16 top,
                  T_word16 right,
                  T_word16 bottom,
                  T_color fill,
                  T_color edge)
{
    GrDrawRectangle(left, top, right, bottom, fill) ;
    GrDrawFrame(left, top, right, bottom, edge) ;
}

/* Where a skill's box goes.  A tier with fewer than three skills keeps
   their columns, so the branch reads as a tree. */
static T_void IBoxPlace(const T_skill *p_skill, T_word16 *p_x, T_word16 *p_y)
{
    *p_x = (T_word16)(TAB_LEFT + p_skill->column * TAB_STEP + 1) ;
    *p_y = (T_word16)(TREE_TOP + p_skill->tier * TIER_STEP) ;
}

static T_void IProfPlace(T_word16 index, T_word16 *p_x, T_word16 *p_y)
{
    *p_x = (T_word16)(TAB_LEFT + (index / PROF_ROWS) * PROF_STEP) ;
    *p_y = (T_word16)(TREE_TOP + (index % PROF_ROWS) * TIER_STEP) ;
}

static T_void ITurnPage(T_sword16 step)
{
    T_word16 i ;

    G_page = (T_word16)((G_page + PAGES + step) % PAGES) ;
    SkillsShowOwnTree() ;
    if (G_page != PAGE_PROFICIENCIES)
        for (i=0; i<G_page; i++)
            SkillsShowNextTree(1) ;
}

static T_sword32 ISkillAt(T_word16 x, T_word16 y)
{
    T_word16 i, bx, by ;
    const T_skill *p_skill ;

    if (G_page == PAGE_PROFICIENCIES) {
        for (i=0; i<PROFICIENCY_UNKNOWN; i++) {
            IProfPlace(i, &bx, &by) ;
            if ((x >= bx) && (x < bx + PROF_WIDTH) &&
                    (y >= by) && (y < by + BOX_HEIGHT))
                return i ;
        }
        return -1 ;
    }

    for (i=0; i<SkillsCount(); i++) {
        p_skill = SkillsGet(i) ;
        if (p_skill->branch != G_branch)
            continue ;
        IBoxPlace(p_skill, &bx, &by) ;
        if ((x >= bx) && (x < bx + BOX_WIDTH) &&
                (y >= by) && (y < by + BOX_HEIGHT))
            return i ;
    }
    return -1 ;
}

static T_void IDrawSkill(T_word16 index)
{
    const T_skill *p_skill = SkillsGet(index) ;
    T_word16 x, y ;
    T_word16 rank = SkillsRank(index) ;
    E_Boolean open ;
    char count[16] ;
    T_color fill, edge, ink ;

    IBoxPlace(p_skill, &x, &y) ;
    open = (!SkillsReserved(index) &&
            (SkillsPointsInBranch(p_skill->branch) >=
                    SkillsTierNeeds(p_skill->tier))) ? TRUE : FALSE ;
    fill = rank ? SHADE_BOX_TAKEN : (open ? SHADE_BOX_OPEN : SHADE_BOX) ;
    edge = ((T_sword32)index == G_pointed) ? INK :
            (SkillsCanRaise(index) ? SHADE_EDGE_LIT : SHADE_EDGE) ;
    ink = open ? INK : INK_DIM ;

    IBox(x, y, (T_word16)(x + BOX_WIDTH - 1), (T_word16)(y + BOX_HEIGHT - 1),
            fill, edge) ;
    ITextCentred(x, (T_word16)(x + BOX_WIDTH), (T_word16)(y + 1),
            p_skill->name, ink) ;
    if (p_skill->maxRank)
        sprintf(count, "%u/%u", rank, p_skill->maxRank) ;
    else
        sprintf(count, "%u", rank) ;
    ITextCentred(x, (T_word16)(x + BOX_WIDTH), (T_word16)(y + 7), count,
            (p_skill->maxRank && (rank >= p_skill->maxRank)) ?
                    INK_GOOD : (open ? INK_TITLE : INK_DIM)) ;
}

static T_void IDrawProficiency(T_word16 index)
{
    E_proficiency which = (E_proficiency)index ;
    T_word16 x, y ;
    E_Boolean given = SkillsProficiencyOfClass(which) ;
    E_Boolean bought = SkillsProficiencyBought(which) ;
    char status[24] ;
    T_color edge ;

    IProfPlace(index, &x, &y) ;
    edge = ((T_sword32)index == G_pointed) ? INK :
            (SkillsCanLearn(which) ? SHADE_EDGE_LIT : SHADE_EDGE) ;
    IBox(x, y, (T_word16)(x + PROF_WIDTH - 1), (T_word16)(y + BOX_HEIGHT - 1),
            bought ? SHADE_BOX_TAKEN : (given ? SHADE_BOX : SHADE_BOX_OPEN),
            edge) ;
    ITextCentred(x, (T_word16)(x + PROF_WIDTH), (T_word16)(y + 1),
            SkillsProficiencyName(which), given ? INK_DIM : INK) ;
    if (given)
        strcpy(status, "your class") ;
    else if (bought)
        strcpy(status, "learned") ;
    else
        sprintf(status, "%u points", SkillsProficiencyCost(which)) ;
    ITextCentred(x, (T_word16)(x + PROF_WIDTH), (T_word16)(y + 7), status,
            bought ? INK_GOOD : (given ? INK_DIM : INK_TITLE)) ;
}

static T_void IDrawProficiencyInfo(T_void)
{
    E_proficiency which = (E_proficiency)G_pointed ;

    IBox(TAB_LEFT, INFO_TOP, RESET_RIGHT, INFO_BOTTOM, SHADE_BOX, SHADE_EDGE) ;
    if (G_notice != NULL) {
        ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 9, G_notice, INK_BAD) ;
    } else if (G_pointed < 0) {
        ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 5,
                "Learn to use what your class cannot.", INK) ;
        ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 13,
                "Click one to buy it with points.", INK_DIM) ;
    } else {
        ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 2,
                SkillsProficiencyName(which), INK_TITLE) ;
        ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 9,
                SkillsProficiencyDescription(which), INK) ;
        if (SkillsProficiencyOfClass(which))
            ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 16,
                    "Your class can do this already.", INK_DIM) ;
    }
}

static T_void IDrawInfo(T_void)
{
    const T_skill *p_skill ;
    char line[96] ;

    IBox(TAB_LEFT, INFO_TOP, RESET_RIGHT, INFO_BOTTOM, SHADE_BOX, SHADE_EDGE) ;
    if (G_notice != NULL) {
        ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 9, G_notice, INK_BAD) ;
        return ;
    }
    p_skill = (G_pointed >= 0) ? SkillsGet((T_word16)G_pointed) : NULL ;
    if (p_skill == NULL) {
        ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 5,
                "Click a skill to spend a point on it.", INK) ;
        ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 13,
                "Points spent in a branch open its lower rows.", INK_DIM) ;
        return ;
    }
    if (p_skill->maxRank)
        sprintf(line, "%s  (rank %u of %u)", p_skill->name,
                SkillsRank((T_word16)G_pointed), p_skill->maxRank) ;
    else
        sprintf(line, "%s  (rank %u, no limit)", p_skill->name,
                SkillsRank((T_word16)G_pointed)) ;
    ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 2, line, INK_TITLE) ;
    sprintf(line, "%s%s", p_skill->description,
            (p_skill->maxRank != 1) ? " per rank" : "") ;
    ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 9, line, INK) ;
    if (SkillsReserved((T_word16)G_pointed)) {
        ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 16,
                "Only its own family can learn this.", INK_BAD) ;
    } else if (SkillsPointsInBranch(p_skill->branch) <
            SkillsTierNeeds(p_skill->tier)) {
        sprintf(line, "Needs %u ranks in %s", SkillsTierNeeds(p_skill->tier),
                SkillsBranchName(p_skill->branch)) ;
        ITextCentred(TAB_LEFT, RESET_RIGHT, INFO_TOP + 16, line, INK_BAD) ;
    }
}

static T_void IDraw(T_void)
{
    T_word16 i, x ;
    char line[64] ;

    GrScreenSet(GRAPHICS_ACTUAL_SCREEN) ;
    MouseHide() ;

    /* All of the panel but where the close button is. */
    GrDrawRectangle(PANEL_LEFT, PANEL_TOP, CLOSE_LEFT - 1, TITLE_BOTTOM + 1,
            SHADE_PANEL) ;
    GrDrawRectangle(CLOSE_RIGHT + 1, PANEL_TOP, PANEL_RIGHT, TITLE_BOTTOM + 1,
            SHADE_PANEL) ;
    GrDrawRectangle(PANEL_LEFT, TITLE_BOTTOM + 2, PANEL_RIGHT, PANEL_BOTTOM,
            SHADE_PANEL) ;
    GrDrawFrame(PANEL_LEFT, PANEL_TOP, PANEL_RIGHT, PANEL_BOTTOM,
            SHADE_EDGE) ;
    IBox(TAB_LEFT, TITLE_TOP, TITLE_RIGHT, TITLE_BOTTOM, SHADE_BOX_OPEN,
            SHADE_EDGE) ;
    if (G_page == PAGE_PROFICIENCIES)
        strcpy(line, "Proficiencies") ;
    else if (SkillsTreeIsForeign())
        sprintf(line, "%s (%u points a rank)", SkillsTreeName(),
                SkillsRankCost()) ;
    else
        sprintf(line, "%s (%s)", SkillsTreeName(),
                SkillsTreeIsShared() ? "open to all" : "your own") ;
    ITextCentred(TAB_LEFT, TITLE_RIGHT, TITLE_TOP + 3,
            SkillsHaveTree() ? line : SkillsTreeName(), INK_TITLE) ;
    if (SkillsHaveTree()) {
        IBox(TAB_LEFT, TITLE_TOP, TAB_LEFT + ARROW_WIDTH, TITLE_BOTTOM,
                SHADE_BOX, SHADE_EDGE_LIT) ;
        ITextCentred(TAB_LEFT, TAB_LEFT + ARROW_WIDTH + 1, TITLE_TOP + 3,
                "<", INK_TITLE) ;
        IBox(TITLE_RIGHT - ARROW_WIDTH, TITLE_TOP, TITLE_RIGHT, TITLE_BOTTOM,
                SHADE_BOX, SHADE_EDGE_LIT) ;
        ITextCentred(TITLE_RIGHT - ARROW_WIDTH, TITLE_RIGHT + 1,
                TITLE_TOP + 3, ">", INK_TITLE) ;
    }

    if (!SkillsHaveTree()) {
        ITextCentred(PANEL_LEFT, PANEL_RIGHT, 75,
                "Your class has no skills.", INK) ;
    } else {
        sprintf(line, "Points to spend: %lu",
                (unsigned long)SkillsPointsFree()) ;
        IText(TAB_LEFT + 2, POINTS_TOP + 2, line,
                SkillsPointsFree() ? INK_GOOD : INK_DIM) ;
        IBox(RESET_LEFT, POINTS_TOP, RESET_RIGHT, POINTS_BOTTOM,
                SHADE_BOX_OPEN, SHADE_EDGE) ;
        sprintf(line, "Reset: %lu cp", (unsigned long)SkillsRespecCost()) ;
        ITextCentred(RESET_LEFT, RESET_RIGHT, POINTS_TOP + 2, line,
                SkillsPointsSpent() ? INK : INK_DIM) ;

        if (G_page == PAGE_PROFICIENCIES) {
            E_spellsSpellSystemType book = StatsGetPlayerSpellSystem() ;
            E_Boolean more = (SkillsNextBook(book) != book) ? TRUE : FALSE ;

            IBox(TAB_LEFT, TAB_TOP, RESET_RIGHT, TAB_BOTTOM,
                    SHADE_BOX, more ? SHADE_EDGE_LIT : SHADE_EDGE) ;
            sprintf(line, "Spell book: %s%s", SkillsBookName(book),
                    more ? "  (click, or B in a mission)" : "") ;
            ITextCentred(TAB_LEFT, RESET_RIGHT, TAB_TOP + 2, line,
                    more ? INK_TITLE : INK_DIM) ;
        }
        for (i=0; (G_page != PAGE_PROFICIENCIES) && (i<SKILL_BRANCHES); i++) {
            x = (T_word16)(TAB_LEFT + i * TAB_STEP) ;
            IBox(x, TAB_TOP, (T_word16)(x + TAB_WIDTH - 1), TAB_BOTTOM,
                    (i == G_branch) ? SHADE_BOX_TAKEN : SHADE_BOX,
                    (i == G_branch) ? SHADE_EDGE_LIT : SHADE_EDGE) ;
            sprintf(line, "%s (%lu)", SkillsBranchName(i),
                    (unsigned long)SkillsPointsInBranch(i)) ;
            ITextCentred(x, (T_word16)(x + TAB_WIDTH), TAB_TOP + 2, line,
                    (i == G_branch) ? INK_TITLE : INK_DIM) ;
        }

        if (G_page == PAGE_PROFICIENCIES) {
            for (i=0; i<PROFICIENCY_UNKNOWN; i++)
                IDrawProficiency(i) ;
            IDrawProficiencyInfo() ;
        } else {
            for (i=0; i<SkillsCount(); i++)
                if (SkillsGet(i)->branch == G_branch)
                    IDrawSkill(i) ;
            IDrawInfo() ;
        }
    }

    MouseShow() ;
}

T_void SkillUIStart(T_word32 formNum)
{
    IOpenFont() ;
    SkillsShowOwnTree() ;
    G_page = 0 ;
    G_pointed = -1 ;
    G_notice = NULL ;
    G_changed = TRUE ;
}

T_void SkillUIEnd(T_void)
{
    /* What was bought is kept. */
    StatsSaveCharacter(StatsGetActive()) ;
    SkillsShowOwnTree() ;
    ICloseFont() ;
}

T_void SkillUIUpdate(T_void)
{
    T_word16 x, y ;
    T_sword32 at ;

    MouseGetPosition(&x, &y) ;
    at = ISkillAt(x, y) ;
    if (at != G_pointed) {
        G_pointed = at ;
        G_notice = NULL ;
        G_changed = TRUE ;
    }
    if (G_changed) {
        G_changed = FALSE ;
        IDraw() ;
    }
}

/* The town screens are told of a press once, and of nothing else. */
T_void SkillUIHandleMouse(
           E_mouseEvent event,
           T_word16 x,
           T_word16 y,
           T_buttonClick buttons)
{
    T_sword32 at ;
    T_word16 branch ;

    if (!SkillsHaveTree() || (event != MOUSE_EVENT_START) ||
            !(buttons & MOUSE_BUTTON_LEFT))
        return ;

    G_notice = NULL ;
    G_changed = TRUE ;
    at = ISkillAt(x, y) ;
    if ((at >= 0) && (G_page == PAGE_PROFICIENCIES)) {
        G_pointed = at ;
        if (!SkillsLearn((E_proficiency)at) &&
                !SkillsProficiencyOfClass((E_proficiency)at) &&
                !SkillsProficiencyBought((E_proficiency)at))
            G_notice = "You don't have enough points." ;
    } else if (at >= 0) {
        G_pointed = at ;
        if (!SkillsRaise((T_word16)at) && !SkillsReserved((T_word16)at) &&
                (SkillsPointsFree() < SkillsRankCost()))
            G_notice = SkillsPointsFree() ?
                    "A rank here costs 2 points." :
                    "You have no points to spend." ;
    } else if ((y >= TITLE_TOP) && (y <= TITLE_BOTTOM) && (x >= TAB_LEFT) &&
            (x <= TITLE_RIGHT)) {
        if (x <= TAB_LEFT + ARROW_WIDTH)
            ITurnPage(-1) ;
        else if (x >= TITLE_RIGHT - ARROW_WIDTH)
            ITurnPage(1) ;
        G_pointed = -1 ;
    } else if ((G_page == PAGE_PROFICIENCIES) && (y >= TAB_TOP) &&
            (y <= TAB_BOTTOM) && (x >= TAB_LEFT) && (x <= RESET_RIGHT)) {
        if (SkillsNextBook(StatsGetPlayerSpellSystem()) !=
                StatsGetPlayerSpellSystem())
            SpellsNextBook() ;
    } else if ((G_page != PAGE_PROFICIENCIES) && (y >= TAB_TOP) &&
            (y <= TAB_BOTTOM) && (x >= TAB_LEFT)) {
        branch = (T_word16)((x - TAB_LEFT) / TAB_STEP) ;
        if (branch < SKILL_BRANCHES)
            G_branch = branch ;
    } else if ((y >= POINTS_TOP) && (y <= POINTS_BOTTOM) &&
            (x >= RESET_LEFT) && (x <= RESET_RIGHT) && SkillsPointsSpent()) {
        if (InventoryObjectIsInMouseHand())
            G_notice = "Put down what you are holding first." ;
        else if (!SkillsRespec())
            G_notice = "You can't afford that!" ;
    }
}

T_void SkillUIStoreStart(T_word32 formNum)
{
    StoreUIStart(formNum) ;
    IOpenFont() ;
}

T_void SkillUIStoreEnd(T_void)
{
    ICloseFont() ;
    StoreUIEnd() ;
}

T_void SkillUIStoreUpdate(T_void)
{
    char line[32] ;

    StoreUIUpdate() ;
    GrScreenSet(GRAPHICS_ACTUAL_SCREEN) ;
    MouseHide() ;
    IBox(STORE_BUTTON_LEFT, STORE_BUTTON_TOP,
            STORE_BUTTON_RIGHT, STORE_BUTTON_BOTTOM,
            SHADE_BOX_OPEN,
            SkillsHaveTree() && SkillsPointsFree() ?
                    SHADE_EDGE_LIT : SHADE_EDGE) ;
    strcpy(line, "Skills") ;
    ITextCentred(STORE_BUTTON_LEFT, STORE_BUTTON_RIGHT,
            STORE_BUTTON_TOP + 1, line, INK_TITLE) ;
    MouseShow() ;
}

T_void SkillUIStoreHandleMouse(
           E_mouseEvent event,
           T_word16 x,
           T_word16 y,
           T_buttonClick buttons)
{
    if ((x >= STORE_BUTTON_LEFT) && (x <= STORE_BUTTON_RIGHT) &&
            (y >= STORE_BUTTON_TOP) && (y <= STORE_BUTTON_BOTTOM)) {
        if ((event == MOUSE_EVENT_START) && (buttons & MOUSE_BUTTON_LEFT))
            ClientSetNextPlace(
                    HARDFORM_GOTO_PLACE_OFFSET + HARD_FORM_SKILLS, 0) ;
        return ;
    }
    StoreHandleTransaction(event, x, y, buttons) ;
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  SKILLUI.C
 *-------------------------------------------------------------------------*/
