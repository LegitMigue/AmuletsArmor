/*-------------------------------------------------------------------------*
 * File:  STATSUI.C
 *-------------------------------------------------------------------------*/
/**
 * The statistics panel has the character sheet of the original and, behind
 * it, pages that add everything up: attributes, blows, defence, magic, the
 * body, the campaign and the effects in force.  The arrows in the title bar
 * turn the pages, and so does a click on the panel.  A click on one of the
 * six attributes, in the sheet or in their page, opens its card: what it
 * raises, what it gives now and what more of it would give.
 *
 * @addtogroup STATSUI
 * @brief Statistics detail pages
 * @{
 *
 *<!-----------------------------------------------------------------------*/
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "BANNER.H"
#include "DIFFIC.H"
#include "LOOT.H"
#include "EFFECT.H"
#include "GRAPHICS.H"
#include "MOUSEMOD.H"
#include "RESOURCE.H"
#include "SKILLS.H"
#include "SPELTYPE.H"
#include "STATS.H"
#include "STATSUI.H"

/* In the 320x200 of the interface. */
#define PANEL_LEFT      214
#define PANEL_RIGHT     315
#define BODY_TOP        15
#define BODY_BOTTOM     147
#define TITLE_TOP       4
#define TITLE_BOTTOM    12
#define BACK_LEFT       213
#define BACK_RIGHT      220
#define NEXT_LEFT       294
#define NEXT_RIGHT      301
#define CLOSE_LEFT      303
#define STATUS_WIDTH    29          /* what a box of the status bar shows */
#define HEADING_Y       17
#define FIRST_LINE_Y    27
#define LINE_STEP       8
#define MAX_LINES       15

/* Where the six attributes are, in the sheet and in their page. */
#define SHEET_NAMES_LEFT    282
#define SHEET_FIRST_Y       35
#define SHEET_STEP          10
#define LIST_STEP           (2 * LINE_STEP)

/* Colours of the game's palette. */
#define SHADE_BODY      69
#define SHADE_HEADING   66
#define SHADE_EDGE      74
#define INK             31
#define INK_LABEL       24
#define INK_TITLE       32
#define INK_GOOD        129
#define INK_BAD         41
#define INK_SHADOW      0

typedef enum {
    PAGE_SHEET,             /* the original's */
    PAGE_ATTRIBUTES,
    PAGE_ATTACK,
    PAGE_DEFENCE,
    PAGE_MAGIC,
    PAGE_BODY,
    PAGE_CAMPAIGN,
    PAGE_SPECIAL,           /* what the special skills give */
    PAGE_EFFECTS,
    PAGE_COUNT
} E_page ;

typedef struct {
    char label[24] ;
    char value[24] ;
    T_color color ;
} T_line ;

static E_page G_page = PAGE_SHEET ;
static int G_card = -1 ;                /* the attribute looked into, or none */
static T_line G_lines[MAX_LINES] ;
static T_word16 G_numLines ;
static T_resourceFile G_fontFile ;
static T_resource G_fontResource ;
static T_bitfont *G_p_font = NULL ;

static T_void ILine(const char *p_label, T_color color, const char *p_format, ...)
{
    va_list args ;
    T_line *p_line ;

    if (G_numLines >= MAX_LINES)
        return ;
    p_line = G_lines + G_numLines++ ;
    snprintf(p_line->label, sizeof(p_line->label), "%s", p_label) ;
    va_start(args, p_format) ;
    vsnprintf(p_line->value, sizeof(p_line->value), p_format, args) ;
    va_end(args) ;
    p_line->color = color ;
}

/* Health, mana and damage are kept in hundredths. */
static const char *IHundredths(T_word32 amount)
{
    static char text[4][16] ;
    static int next = 0 ;
    char *p_text = text[next = (next + 1) % 4] ;

    if (amount >= 100000)
        snprintf(p_text, 16, "%lu", (unsigned long)(amount / 100)) ;
    else
        snprintf(p_text, 16, "%lu.%lu", (unsigned long)(amount / 100),
                (unsigned long)((amount / 10) % 10)) ;
    return p_text ;
}

static T_void IBonus(const char *p_label, T_word32 percent)
{
    /* Magic can make a spell worth thousands of the original's. */
    if (percent >= 1000)
        ILine(p_label, INK_GOOD, "x%lu", (unsigned long)(percent / 100 + 1)) ;
    else
        ILine(p_label, percent ? INK_GOOD : INK_LABEL, "+%lu%%",
                (unsigned long)percent) ;
}

/* In the order of the sheet. */
#define NUM_CARDS 6

static const struct {
    E_statsAttributeType attribute ;
    const char *name ;
} G_attributes[NUM_CARDS] = {
    { ATTRIBUTE_STRENGTH, "Strength" },
    { ATTRIBUTE_CONSTITUTION, "Constitution" },
    { ATTRIBUTE_ACCURACY, "Accuracy" },
    { ATTRIBUTE_STEALTH, "Stealth" },
    { ATTRIBUTE_MAGIC, "Magic" },
    { ATTRIBUTE_SPEED, "Speed" },
} ;

static T_void IAttributes(T_void)
{
    char detail[24] ;
    T_word16 i ;

    for (i=0; i<NUM_CARDS; i++) {
        int total = StatsGetPlayerAttribute(G_attributes[i].attribute) ;
        int mod = StatsGetPlayerAttributeMod(G_attributes[i].attribute) ;
        int skills = StatsGetPlayerAttributeFromSkills(
                G_attributes[i].attribute) ;

        ILine(G_attributes[i].name,
                (mod > 0) ? INK_GOOD : ((mod < 0) ? INK_BAD : INK),
                "%d", total) ;
        snprintf(detail, sizeof(detail), "  own %d", total - mod - skills) ;
        if (skills)
            ILine(detail, INK_LABEL, "%+d sk %+d", mod, skills) ;
        else
            ILine(detail, INK_LABEL, "worn %+d", mod) ;
    }
    ILine("Level", INK, "%d", (int)StatsGetPlayerLevel()) ;
    ILine("Click one to learn more", INK_TITLE, "%s", "") ;
}

/* A part of a card: what is raised, in the colour of a heading. */
static T_void IHead(const char *p_label)
{
    ILine(p_label, INK_TITLE, "%s", "") ;
}

/* A figure that only grows up to, or from, some value of the attribute. */
static T_void IRange(int value, int from, int to)
{
    if (value < from)
        ILine("  starts past", INK_LABEL, "%d", from) ;
    else if (to && (value >= to))
        ILine("  at its limit", INK_GOOD, "%d", to) ;
    else if (to)
        ILine("  grows up to", INK, "%d", to) ;
    else
        ILine("  has no limit", INK_GOOD, "%s", "") ;
}

static T_void IStrength(const T_statsFigures *p_f)
{
    int total = StatsGetPlayerAttribute(ATTRIBUTE_STRENGTH) ;
    T_word32 least = total ? (p_f->blowLeast * 10) / total : 0 ;
    T_word32 load = total ? (StatsGetPlayerMaxLoad() * 10UL) / total : 0 ;

    IHead("Damage of your blows") ;
    ILine("  now", INK, "%s - %s", IHundredths(p_f->blowLeast),
            IHundredths(p_f->blowMost)) ;
    ILine("  10 more give", INK_GOOD, "+%s - %s", IHundredths(least),
            IHundredths(2 * least)) ;
    ILine("  has no limit", INK_GOOD, "%s", "") ;
    ILine("  with this weapon", INK_LABEL, "%s", "") ;
    IHead("Load you can carry") ;
    ILine("  now", INK, "%d.%d kg",
            StatsGetPlayerMaxLoad() / 10, StatsGetPlayerMaxLoad() % 10) ;
    ILine("  10 more give", INK_GOOD, "+%lu.%lu kg",
            (unsigned long)(load / 10), (unsigned long)(load % 10)) ;
}

/* What ten more of an attribute add each minute to a regeneration that is
   so many times attribute x (level + 5), in hundredths, with a full belly. */
static T_word32 IRegenOfTen(T_word32 halves, T_word32 divisor)
{
    T_word32 step = (10UL * (StatsGetPlayerLevel() + 5) * halves) / 2 ;

    step = SkillsRaised(step,
            (divisor == 8) ? SKILL_HEALTH_REGEN : SKILL_MANA_REGEN) ;
    return (step * 10) / divisor ;
}

/* The line for ten more of an attribute in a regeneration, unless it has
   reached the most that STATS.C allows it. */
static T_void IRegenLine(int own, T_word32 halves, T_word32 divisor,
        T_word32 ceiling)
{
    if ((T_word32)own * (StatsGetPlayerLevel() + 5) * halves / 2 >= ceiling)
        ILine("  at its limit", INK_GOOD, "%s", "") ;
    else
        ILine("  10 more give", INK_GOOD, "+%s",
                IHundredths(IRegenOfTen(halves, divisor))) ;
}

static T_void IConstitution(const T_statsFigures *p_f)
{
    int total = StatsGetPlayerAttribute(ATTRIBUTE_CONSTITUTION) ;
    int own = StatsGetPlayerConstitution() ;
    int worn = StatsGetPlayerWorn(ATTRIBUTE_CONSTITUTION) ;
    T_word32 gain = SkillsRaised((own + 10) * 10, SKILL_MAX_HEALTH) ;

    IHead("Health per new level") ;
    ILine("  next level", INK, "+%s", IHundredths(gain)) ;
    ILine("  10 more give", INK_GOOD, "+%s",
            IHundredths(SkillsRaised(100, SKILL_MAX_HEALTH))) ;
    IHead("Health a minute") ;
    ILine("  now", INK, "%s", IHundredths(p_f->healthPerMinute)) ;
    IRegenLine(worn, 2, 8, G_activeStats->MaxHealth / 4) ;
    ILine("  (at the next level)", INK_LABEL, "%s", "") ;
    IHead("Poison wears off") ;
    ILine("  every 6 seconds", INK, "%d", (total / 4 < 5) ? 5 : total / 4) ;
    IHead("Worn or cast points") ;
    ILine("  each gives health", INK, "+%s",
            IHundredths(SkillsRaised(
                    StatsPointsPerModifier(ATTRIBUTE_CONSTITUTION),
                    SKILL_MAX_HEALTH))) ;
    ILine("  you have now", p_f->healthFromWorn ? INK_GOOD : INK_LABEL,
            "+%s", IHundredths(SkillsRaised(p_f->healthFromWorn,
                    SKILL_MAX_HEALTH))) ;
}

/* What the weapon in hand multiplies spells or bolts by. */
static T_void IFocusLine(const char *p_label, E_Boolean isBolt)
{
    T_word32 focus = StatsProjectileFocus(isBolt) ;
    char text[24] ;

    sprintf(text, "x%lu.%02lu", (unsigned long)(focus / 100),
            (unsigned long)(focus % 100)) ;
    ILine(p_label, (focus > 100) ? INK_GOOD : INK_LABEL, "%s", text) ;
}

static T_void IAccuracy(const T_statsFigures *p_f)
{
    int total = StatsGetPlayerAttribute(ATTRIBUTE_ACCURACY) ;
    int worn = StatsGetPlayerWorn(ATTRIBUTE_ACCURACY) ;
    T_word32 bolt = StatsProjectileGain(TRUE) ;

    IHead("Critical hit chance") ;
    ILine("  now", INK, "%lu%%", (unsigned long)p_f->criticalChance) ;
    {
        int room = STATS_ACCURACY_FOR_CRITICAL - total ;

        room = (room < 0) ? 0 : ((room > 10) ? 10 : room) ;
        ILine("  10 more give", room ? INK_GOOD : INK_LABEL, "+%d%%",
                room / 2) ;
    }
    IRange(total, 0, STATS_ACCURACY_FOR_CRITICAL) ;
    IHead("Critical hit damage") ;
    ILine("  now", INK, "x%lu.%02lu",
            (unsigned long)(p_f->criticalDamage / 100),
            (unsigned long)(p_f->criticalDamage % 100)) ;
    IRange(total, STATS_ACCURACY_FOR_CRITICAL, STATS_ACCURACY_FOR_CRITICAL + 450) ;
    IHead("Aim help") ;
    IRange(worn, 0, STATS_ACCURACY_FOR_AIM) ;
    IHead("Bolt and arrow damage") ;
    ILine("  now", INK, "+%lu%%", (unsigned long)p_f->boltDamage) ;
    if (total >= 100)
        ILine("  10 more give", INK_GOOD, "+%lu%%", (unsigned long)bolt) ;
    else
        IRange(total, 100, 0) ;
    IFocusLine("  crossbow in hand", TRUE) ;
}

static T_void IStealth(const T_statsFigures *p_f)
{
    int total = StatsGetPlayerAttribute(ATTRIBUTE_STEALTH) ;
    int worn = StatsGetPlayerWorn(ATTRIBUTE_STEALTH) ;
    int hide = ((worn > STATS_STEALTH_FOR_HIDING) ?
            STATS_STEALTH_FOR_HIDING : worn) / 2 ;
    int pick = worn ;
    int pickLimit = 100 ;
    int skillHide = (int)SkillsValue(SKILL_HIDE) ;
    int skillPick = (int)SkillsValue(SKILL_LOCKPICK) ;

    if ((StatsGetPlayerClassType() == CLASS_MERCENARY) ||
            (StatsGetPlayerClassType() == CLASS_MAGICIAN)) {
        pick /= 2 ;
        pickLimit = 200 ;
    }
    pick += skillPick ;
    if (pick > 100)
        pick = 100 ;

    IHead("Going unnoticed") ;
    ILine("  chance now", INK, "%d%%",
            (hide / 2 + skillHide > 100) ? 100 : hide / 2 + skillHide) ;
    IRange(worn, 0, STATS_STEALTH_FOR_HIDING) ;
    IHead("Picking locks, stealing") ;
    ILine("  chance now", INK, "%d%%", pick) ;
    IRange(worn, 0, pickLimit) ;
    IHead("Dodging blows") ;
    ILine("  chance now", INK, "%lu%%", (unsigned long)p_f->dodgeChance) ;
    IRange(total, STATS_STEALTH_FOR_DODGE, STATS_STEALTH_FOR_DODGE + 250) ;
}

static T_void IMagicCard(const T_statsFigures *p_f)
{
    int total = StatsGetPlayerAttribute(ATTRIBUTE_MAGIC) ;
    int own = StatsGetPlayerMagic() ;
    T_word32 level = StatsGetPlayerLevel() ;
    T_word32 halves = 2 ;

    switch (StatsGetPlayerClassType()) {
        case CLASS_WARLOCK:
        case CLASS_MAGICIAN:    halves = 3 ;    break ;
        case CLASS_PRIEST:
        case CLASS_MAGE:        halves = 6 ;    break ;
        default:                                break ;
    }

    IHead("Mana per new level") ;
    ILine("  next level", INK, "+%s",
            IHundredths(SkillsRaised((own + 10) * 10, SKILL_MAX_MANA))) ;
    IHead("Mana a minute") ;
    ILine("  now", INK, "%s", IHundredths(p_f->manaPerMinute)) ;
    IRegenLine(StatsGetPlayerWorn(ATTRIBUTE_MAGIC), halves, 4,
            G_activeStats->MaxMana) ;
    IHead("Spells do not fizzle") ;
    ILine("  magic + 2 x level", INK, "%lu",
            (unsigned long)(total + 2 * level +
                    SkillsValue(SKILL_SPELL_FOCUS))) ;
    ILine("  + the spell's own", INK_LABEL, "%s", "") ;
    ILine("  100 never fails", INK_LABEL, "%s", "") ;
    IHead("Past 100, 10 more give") ;
    ILine("  spell damage", (total >= 100) ? INK_GOOD : INK_LABEL, "+%lu%%",
            (unsigned long)StatsProjectileGain(FALSE)) ;
    ILine("  healing spells", (total >= 100) ? INK_GOOD : INK_LABEL, "+%lu%%",
            (unsigned long)SkillsRaised((15 + level) * 10 / 15,
                    SKILL_HEALING)) ;
    ILine("  spell bonuses", (total >= 100) ? INK_GOOD : INK_LABEL, "%s",
            "+10%") ;
    IFocusLine("  weapon in hand", FALSE) ;
}

static T_void ISpeed(void)
{
    int total = StatsGetPlayerAttribute(ATTRIBUTE_SPEED) ;

    IHead("Running and walking") ;
    ILine("  running now", INK, "%d%%",
            (int)(StatsGetMaxVRunning() * 100 / 51)) ;
    IRange(total, 0, STATS_SPEED_FOR_MOVEMENT) ;
    IHead("Quicker blows") ;
    ILine("  speed now", INK, "%lu%%",
            (unsigned long)(StatsGetPlayerAttackSpeed() / 1500)) ;
    ILine("  up to 100 + weapon,", INK_LABEL, "%s", "") ;
    ILine("  and again past 120", INK_LABEL, "%s", "") ;
    IRange(total, STATS_SPEED_FOR_BONUS, STATS_SPEED_FOR_BONUS + 180) ;
    IHead("Jumps and safe falls") ;
    ILine("  jump now", INK, "%lu%%",
            (unsigned long)(StatsGetJumpPower() * 100 / (75 << 8))) ;
    IRange(total, STATS_SPEED_FOR_BONUS, STATS_SPEED_FOR_BONUS + 240) ;
}

static T_void IAttack(const T_statsFigures *p_f)
{
    static const struct {
        E_playerEffectType effect ;
        const char *name ;
    } elements[] = {
        { PLAYER_EFFECT_FIRE_ATTACK, "fire " },
        { PLAYER_EFFECT_ACID_ATTACK, "acid " },
        { PLAYER_EFFECT_POISON_ATTACK, "poison " },
        { PLAYER_EFFECT_ELECTRICITY_ATTACK, "shock " },
        { PLAYER_EFFECT_PIERCING_ATTACK, "pierce " },
        { PLAYER_EFFECT_MANA_DRAIN_ATTACK, "drain " },
    } ;
    char found[64] = "" ;
    T_word16 i ;

    ILine("Blow", INK, "%s - %s", IHundredths(p_f->blowLeast),
            IHundredths(p_f->blowMost)) ;
    ILine("Critical chance", INK, "%lu%%", (unsigned long)p_f->criticalChance) ;
    ILine("Critical hit", INK, "x%lu.%02lu",
            (unsigned long)(p_f->criticalDamage / 100),
            (unsigned long)(p_f->criticalDamage % 100)) ;
    /* Next to the quickest the original allows. */
    ILine("Attack speed", INK, "%lu%%",
            (unsigned long)(StatsGetPlayerAttackSpeed() / 1500)) ;
    IBonus("vs unhurt foes", SkillsValue(SKILL_OPENING_DAMAGE)) ;
    IBonus("vs dying foes", SkillsValue(SKILL_FINISHING_DAMAGE)) ;
    ILine("Heals per blow", INK, "%lu.%lu%%",
            (unsigned long)(SkillsValue(SKILL_LIFE_ON_HIT) / 10),
            (unsigned long)(SkillsValue(SKILL_LIFE_ON_HIT) % 10)) ;
    ILine("Heals per critical", INK, "%lu.%lu%%",
            (unsigned long)(SkillsValue(SKILL_LIFE_ON_CRITICAL) / 10),
            (unsigned long)(SkillsValue(SKILL_LIFE_ON_CRITICAL) % 10)) ;
    ILine("Heals per kill", INK, "%lu.%lu%%",
            (unsigned long)(SkillsValue(SKILL_LIFE_ON_KILL) / 10),
            (unsigned long)(SkillsValue(SKILL_LIFE_ON_KILL) % 10)) ;
    IBonus("Bolt damage", p_f->boltDamage) ;
    for (i=0; i<sizeof(elements)/sizeof(elements[0]); i++)
        if (EffectPlayerEffectIsActive(elements[i].effect))
            strcat(found, elements[i].name) ;
    ILine("Weapon also does:", INK_LABEL, "%s", "") ;
    ILine("", found[0] ? INK_GOOD : INK_LABEL, "%.23s",
            found[0] ? found : "nothing extra") ;
}

static T_void IResist(const char *p_label, E_playerEffectType effect)
{
    E_Boolean has = EffectPlayerEffectIsActive(effect) ;

    ILine(p_label, has ? INK_GOOD : INK_LABEL, "%s", has ? "yes" : "no") ;
}

static T_void IDefence(const T_statsFigures *p_f)
{
    T_word32 less = SkillsValue(SKILL_DAMAGE_REDUCTION) ;

    ILine("Health", INK, "%lu/%lu",
            (unsigned long)(StatsGetPlayerHealth() / 100),
            (unsigned long)(StatsGetPlayerMaxHealth() / 100)) ;
    ILine("Health a minute", INK, "%s", IHundredths(p_f->healthPerMinute)) ;
    ILine("Armour", INK, "%d", (int)StatsGetPlayerArmorValue()) ;
    ILine("Armour stops", INK, "%d%%", (int)(StatsGetPlayerArmorValue() / 2)) ;
    ILine("Dodge", INK, "%lu%%", (unsigned long)p_f->dodgeChance) ;
    ILine("Skills stop", INK, "%lu%%", (unsigned long)less) ;
    IBonus("  more vs elements", SkillsValue(SKILL_ELEMENT_REDUCTION)) ;
    IBonus("  more when dying", SkillsValue(SKILL_WOUNDED_REDUCTION)) ;
    IResist("Resists fire", PLAYER_EFFECT_RESIST_FIRE) ;
    IResist("Resists acid", PLAYER_EFFECT_RESIST_ACID) ;
    IResist("Resists poison", PLAYER_EFFECT_RESIST_POISON) ;
    IResist("Resists shock", PLAYER_EFFECT_RESIST_ELECTRICITY) ;
    IResist("Resists drain", PLAYER_EFFECT_RESIST_MANA_DRAIN) ;
    IResist("Resists piercing", PLAYER_EFFECT_RESIST_PIERCING) ;
    ILine("Poison in blood", StatsGetPlayerPoisonLevel() ? INK_BAD : INK_LABEL,
            "%d", (int)StatsGetPlayerPoisonLevel()) ;
}

static T_void IMagic(const T_statsFigures *p_f)
{
    const char *p_book ;

    switch (StatsGetPlayerSpellSystem()) {
        case SPELL_SYSTEM_MAGE:     p_book = "Mage" ;      break ;
        case SPELL_SYSTEM_CLERIC:   p_book = "Cleric" ;    break ;
        default:                    p_book = "Arcane" ;    break ;
    }
    ILine("Mana", INK, "%lu/%lu",
            (unsigned long)(StatsGetPlayerMana() / 100),
            (unsigned long)(StatsGetPlayerMaxMana() / 100)) ;
    ILine("Mana a minute", INK, "%s", IHundredths(p_f->manaPerMinute)) ;
    ILine("Spell book", INK, "%s", p_book) ;
    IBonus("Spell damage", p_f->spellDamage) ;
    IBonus("Healing spells", p_f->healing) ;
    IBonus("Spell bonuses", p_f->buffs) ;
    IBonus("Longer spells", SkillsValue(SKILL_SPELL_DURATION)) ;
    ILine("Mana saved", INK, "%lu%%",
            (unsigned long)(100 - SkillsManaCost(100))) ;
    ILine("Fizzle roll", INK, "+%lu",
            (unsigned long)SkillsValue(SKILL_SPELL_FOCUS)) ;
    ILine("Mana per kill", INK, "%lu.%lu%%",
            (unsigned long)(SkillsValue(SKILL_MANA_ON_KILL) / 10),
            (unsigned long)(SkillsValue(SKILL_MANA_ON_KILL) % 10)) ;
    ILine("Mana from worn", p_f->manaFromWorn ? INK_GOOD : INK_LABEL,
            "+%ld", (long)(p_f->manaFromWorn / 100)) ;
    ILine("Health from worn", p_f->healthFromWorn ? INK_GOOD : INK_LABEL,
            "+%ld", (long)(p_f->healthFromWorn / 100)) ;
}

static T_void IBody(T_void)
{
    /* Next to the best the original allows an ordinary character: running
       at 51, jumping at 75<<8 and falling at 31000. */
    ILine("Running speed", INK, "%d%%",
            (int)(StatsGetMaxVRunning() * 100 / 51)) ;
    ILine("Jump", INK, "%lu%%",
            (unsigned long)(StatsGetJumpPower() * 100 / (75 << 8))) ;
    ILine("Safe fall", INK, "%ld%%", (long)(StatsGetMaxFallV() * 100 / 31000)) ;
    ILine("Load", INK, "%d.%d kg",
            StatsGetPlayerLoad() / 10, StatsGetPlayerLoad() % 10) ;
    ILine("Most load", INK, "%d.%d kg",
            StatsGetPlayerMaxLoad() / 10, StatsGetPlayerMaxLoad() % 10) ;
    ILine("Food", INK, "%d%%",
            (int)(StatsGetPlayerFood() * 100 / StatsGetPlayerMaxFood())) ;
    ILine("Water", INK, "%d%%",
            (int)(StatsGetPlayerWater() * 100 / StatsGetPlayerMaxWater())) ;
    IBonus("Rations saved", SkillsValue(SKILL_RATIONS)) ;
}

static T_void ICampaign(T_void)
{
    T_word16 level = (T_word16)DifficultyGet() ;
    T_word32 experience ;

    ILine("Difficulty", INK_TITLE, "%s", DifficultyName(level)) ;
    experience = (T_word32)DifficultyExperience(100) ;
    experience = SkillsRaised(experience, SKILL_EXPERIENCE) ;
    ILine("Experience", INK, "x%lu.%02lu", (unsigned long)(experience / 100),
            (unsigned long)(experience % 100)) ;
    ILine("Experience so far:", INK_LABEL, "%s", "") ;
    ILine("", INK, "%llu", StatsGetPlayerExperience()) ;
    ILine("Next level at:", INK_LABEL, "%s", "") ;
    ILine("", INK, "%llu", StatsGetPlayerExpNeeded()) ;
    if (level != DIFFICULTY_NORMAL) {
        /* in tenths of a % */
        T_word32 chance = LootDropChance() ;

        ILine("New item drops", INK_GOOD, "%lu.%lu%%",
                (unsigned long)(chance / 10), (unsigned long)(chance % 10)) ;
    } else {
        ILine("New item drops", INK_LABEL, "%s", "none") ;
    }
    ILine("Store discount", INK, "%lu%%",
            (unsigned long)(100 - SkillsPrice(100))) ;
    ILine("Skill points spent", INK, "%lu", (unsigned long)SkillsPointsSpent()) ;
    ILine("Skill points free",
            (SkillsHaveTree() && SkillsPointsFree()) ? INK_GOOD : INK, "%lu",
            (unsigned long)(SkillsHaveTree() ? SkillsPointsFree() : 0)) ;
}

/* Only the specialities the character has. */
static T_void ISpecial(T_void)
{
    static const struct {
        E_skillEffect effect ;
        const char *name ;
        const char *format ;
    } list[] = {
        { SKILL_STRENGTH,           "Strength",         "+%lu%%" },
        { SKILL_ACCURACY,           "Accuracy",         "+%lu%%" },
        { SKILL_SPEED,              "Speed",            "+%lu%%" },
        { SKILL_MAGIC,              "Magic",            "+%lu%%" },
        { SKILL_LEVEL_HEALTH,       "Health a level",   "+%lu" },
        { SKILL_LEVEL_MANA,         "Mana a level",     "+%lu" },
        { SKILL_CON_HEALTH,         "Health/100 con",   "+%lu%%" },
        { SKILL_ARMOR_DAMAGE,       "Armour to melee",  "%lu/10%%" },
        { SKILL_MAGIC_DAMAGE,       "Melee/100 mag",    "+%lu%%" },
        { SKILL_MAGIC_ARMOR,        "Armour/100 mag",   "+%lu" },
        { SKILL_STEALTH_CRITICAL,   "Crit/100 stealth", "+%lu%%" },
        { SKILL_RAGE,               "Rage, at most",    "+%lu%%" },
        { SKILL_HALE_DAMAGE,        "When hale",        "+%lu%%" },
        { SKILL_MANA_DAMAGE,        "Full mana",        "+%lu%%" },
        { SKILL_TORMENT_DAMAGE,     "Per Torment",      "+%lu%%" },
        { SKILL_RUSH_DAMAGE,        "After a kill",     "+%lu%%" },
        { SKILL_BOLT_CRITICAL,      "Bolt criticals",   "%lu%%" },
        { SKILL_SPELL_CRITICAL,     "Spell criticals",  "%lu%%" },
        { SKILL_FRAGILE,            "Damage taken",     "+%lu%%" },
        { SKILL_LESS_HEALTH,        "Most health",      "-%lu%%" },
        { SKILL_MANA_SHIELD,        "Paid with mana",   "%lu%%" },
        { SKILL_PAIN_MANA,          "Pain to mana",     "%lu%%" },
        { SKILL_OVERHEAL,           "Overheal to mana", "%lu%%" },
        { SKILL_POTIONS,            "Potions",          "+%lu%%" },
        { SKILL_SAVE_BOLT,          "Bolts spared",     "%lu%%" },
        { SKILL_GOLD,               "Mission gold",     "+%lu%%" },
        { SKILL_QUEST_EXPERIENCE,   "Mission exp",      "+%lu%%" },
        { SKILL_BIG_EXPERIENCE,     "Strong foe exp",   "+%lu%%" },
        { SKILL_BIG_LOOT,           "Strong foe finds", "+%lu%%" },
        { SKILL_FINE_LOOT,          "Finer finds",      "+%lu%%" },
        { SKILL_DOUBLE_LOOT,        "Double finds",     "%lu%%" },
        { SKILL_SELL,               "Selling",          "+%lu%%" },
        { SKILL_OFFERS,             "One more offer",   "%lu%%" },
    } ;
    T_word16 i, more = 0 ;

    for (i=0; i<sizeof(list)/sizeof(list[0]); i++) {
        T_word32 value = SkillsValue(list[i].effect) ;

        if (value == 0)
            continue ;
        if (G_numLines >= MAX_LINES - 1) {
            more++ ;
            continue ;
        }
        ILine(list[i].name,
                ((list[i].effect == SKILL_FRAGILE) ||
                        (list[i].effect == SKILL_LESS_HEALTH)) ?
                                INK_BAD : INK_GOOD,
                list[i].format, (unsigned long)value) ;
    }
    if (more)
        ILine("and more", INK_LABEL, "%d", (int)more) ;
    if (G_numLines == 0) {
        ILine("No special skills.", INK_LABEL, "%s", "") ;
    }
}

static T_void IEffects(T_void)
{
    static const struct {
        E_playerEffectType effect ;
        const char *name ;
        E_Boolean figure ;
    } list[] = {
        { PLAYER_EFFECT_INVULNERABLE, "Invulnerable", FALSE },
        { PLAYER_EFFECT_GOD_MODE, "God mode", FALSE },
        { PLAYER_EFFECT_SHIELD, "Shield", TRUE },
        { PLAYER_EFFECT_STRENGTH_MOD, "Strength", TRUE },
        { PLAYER_EFFECT_CONSTITUTION_MOD, "Constitution", TRUE },
        { PLAYER_EFFECT_ACCURACY_MOD, "Accuracy", TRUE },
        { PLAYER_EFFECT_STEALTH_MOD, "Stealth", TRUE },
        { PLAYER_EFFECT_MAGIC_MOD, "Magic", TRUE },
        { PLAYER_EFFECT_SPEED_MOD, "Speed", TRUE },
        { PLAYER_EFFECT_HEALTH_REGEN_MOD, "Health regen", TRUE },
        { PLAYER_EFFECT_MANA_REGEN_MOD, "Mana regen", TRUE },
        { PLAYER_EFFECT_MOD_JUMP_POWER, "Jump", FALSE },
        { PLAYER_EFFECT_FLY, "Flying", FALSE },
        { PLAYER_EFFECT_LAVA_WALK, "Lava walking", FALSE },
        { PLAYER_EFFECT_WATER_WALK, "Water walking", FALSE },
        { PLAYER_EFFECT_WATER_BREATHING, "Water breathing", FALSE },
        { PLAYER_EFFECT_NIGHT_VISION, "Night vision", FALSE },
        { PLAYER_EFFECT_ETERNAL_NOURISHMENT, "Eternal nourishment", FALSE },
        { PLAYER_EFFECT_FOOD_CONSERVATION, "Saves food", FALSE },
        { PLAYER_EFFECT_WATER_CONSERVATION, "Saves water", FALSE },
        { PLAYER_EFFECT_DEATH_WARD, "Death ward", FALSE },
    } ;
    T_word16 i, more = 0 ;

    for (i=0; i<sizeof(list)/sizeof(list[0]); i++) {
        if (!EffectPlayerEffectIsActive(list[i].effect))
            continue ;
        if (G_numLines >= MAX_LINES - 1) {
            more++ ;
            continue ;
        }
        if (list[i].figure) {
            long sum = (long)EffectSumPlayerEffect(list[i].effect) ;

            /* An eighth of it in health, or a quarter in mana, comes every
               six seconds: shown as what that makes in a minute. */
            if ((list[i].effect == PLAYER_EFFECT_HEALTH_REGEN_MOD) ||
                    (list[i].effect == PLAYER_EFFECT_MANA_REGEN_MOD)) {
                long minute = sum * 10 /
                        ((list[i].effect == PLAYER_EFFECT_MANA_REGEN_MOD) ?
                                4 : 8) ;

                ILine(list[i].name, (sum < 0) ? INK_BAD : INK_GOOD,
                        "%c%s a min", (sum < 0) ? '-' : '+',
                        IHundredths((T_word32)labs(minute))) ;
            } else {
                ILine(list[i].name, (sum < 0) ? INK_BAD : INK_GOOD, "%+ld",
                        sum) ;
            }
        } else {
            ILine(list[i].name, INK_GOOD, "%s", "on") ;
        }
    }
    if (more)
        ILine("and more", INK_LABEL, "%d", (int)more) ;
    if (G_numLines == 0)
        ILine("Nothing in force.", INK_LABEL, "%s", "") ;
}

static const char *IBuild(T_void)
{
    T_statsFigures figures ;

    G_numLines = 0 ;
    StatsGetFigures(&figures) ;
    if (G_card >= 0) {
        static char title[24] ;

        switch (G_attributes[G_card].attribute) {
            case ATTRIBUTE_STRENGTH:     IStrength(&figures) ;      break ;
            case ATTRIBUTE_CONSTITUTION: IConstitution(&figures) ;  break ;
            case ATTRIBUTE_ACCURACY:     IAccuracy(&figures) ;      break ;
            case ATTRIBUTE_STEALTH:      IStealth(&figures) ;       break ;
            case ATTRIBUTE_MAGIC:        IMagicCard(&figures) ;     break ;
            default:                     ISpeed() ;                 break ;
        }
        snprintf(title, sizeof(title), "%s %d", G_attributes[G_card].name,
                (int)StatsGetPlayerAttribute(G_attributes[G_card].attribute)) ;
        return title ;
    }
    switch (G_page) {
        case PAGE_ATTRIBUTES:   IAttributes() ;         return "Attributes" ;
        case PAGE_ATTACK:       IAttack(&figures) ;     return "Attack" ;
        case PAGE_DEFENCE:      IDefence(&figures) ;    return "Defence" ;
        case PAGE_MAGIC:        IMagic(&figures) ;      return "Magic" ;
        case PAGE_BODY:         IBody() ;               return "Body" ;
        case PAGE_CAMPAIGN:     ICampaign() ;           return "Campaign" ;
        case PAGE_SPECIAL:      ISpecial() ;            return "Specials" ;
        case PAGE_EFFECTS:      IEffects() ;            return "Effects" ;
        default:                                        return "" ;
    }
}

static T_word16 IWidth(const char *p_text)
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

static T_void IArrow(T_word16 left, T_word16 right, const char *p_text)
{
    GrDrawRectangle(left, TITLE_TOP, right, TITLE_BOTTOM, SHADE_HEADING) ;
    GrDrawFrame(left, TITLE_TOP, right, TITLE_BOTTOM, SHADE_EDGE) ;
    IText((T_word16)(left + (right - left - IWidth(p_text) + 1) / 2),
            TITLE_TOP + 1, p_text, INK_TITLE) ;
}

E_Boolean StatsUIShowsDetails(T_void)
{
    return ((G_page != PAGE_SHEET) || (G_card >= 0)) ? TRUE : FALSE ;
}

static T_void IOpenFont(T_void)
{
    if (G_p_font == NULL) {
        G_fontFile = ResourceOpen("sample.res") ;
        G_fontResource = ResourceFind(G_fontFile, "FontTiny") ;
        G_p_font = ResourceLock(G_fontResource) ;
    }
}

E_Boolean StatsUIFitsStatusBar(const char *p_text)
{
    IOpenFont() ;
    return (IWidth(p_text) <= STATUS_WIDTH) ? TRUE : FALSE ;
}

/* "now/most" while it fits; past that, what there is now.  The bars beside it
   and the statistics pages still tell how much that is of the most. */
T_void StatsUIStatusFigure(T_byte8 *p_text, T_word32 now, T_word32 most)
{
    sprintf((char *)p_text, "%lu/%lu", (unsigned long)now,
            (unsigned long)most) ;
    if (!StatsUIFitsStatusBar((char *)p_text))
        sprintf((char *)p_text, "%lu", (unsigned long)now) ;
}

T_void StatsUIDraw(T_void)
{
    char heading[32] ;
    const char *p_name ;
    T_word16 i, y ;
    T_screen was ;

    if (!BannerFormIsOpen(BANNER_FORM_STATISTICS))
        return ;
    IOpenFont() ;

    was = GrScreenGet() ;
    GrScreenSet(GRAPHICS_ACTUAL_SCREEN) ;
    MouseHide() ;
    IArrow(BACK_LEFT, BACK_RIGHT, "<") ;
    IArrow(NEXT_LEFT, NEXT_RIGHT, ">") ;
    if (StatsUIShowsDetails()) {
        p_name = IBuild() ;
        GrDrawRectangle(PANEL_LEFT, BODY_TOP, PANEL_RIGHT, BODY_BOTTOM,
                SHADE_BODY) ;
        GrDrawFrame(PANEL_LEFT, BODY_TOP, PANEL_RIGHT, BODY_BOTTOM,
                SHADE_EDGE) ;
        GrDrawRectangle(PANEL_LEFT + 1, BODY_TOP + 1, PANEL_RIGHT - 1,
                FIRST_LINE_Y - 2, SHADE_HEADING) ;
        if (G_card >= 0)
            snprintf(heading, sizeof(heading), "%s", p_name) ;
        else
            snprintf(heading, sizeof(heading), "%s  %d/%d", p_name,
                    (int)G_page + 1, (int)PAGE_COUNT) ;
        IText((T_word16)(PANEL_LEFT +
                (PANEL_RIGHT - PANEL_LEFT - IWidth(heading)) / 2),
                HEADING_Y, heading, INK_TITLE) ;
        for (i=0; i<G_numLines; i++) {
            y = (T_word16)(FIRST_LINE_Y + i * LINE_STEP) ;
            IText(PANEL_LEFT + 3, y, G_lines[i].label,
                    G_lines[i].value[0] ? INK_LABEL : INK) ;
            if (G_lines[i].value[0])
                IText((T_word16)(PANEL_RIGHT - 3 - IWidth(G_lines[i].value)),
                        y, G_lines[i].value, G_lines[i].color) ;
        }
    }
    MouseShow() ;
    GrScreenSet(was) ;
}

T_void StatsUIUpdate(T_void)
{
    StatsUIDraw() ;
}

E_Boolean StatsUIIsAt(T_word16 x, T_word16 y)
{
    if (!BannerFormIsOpen(BANNER_FORM_STATISTICS))
        return FALSE ;
    if ((x < BACK_LEFT) || (x > PANEL_RIGHT) || (y > BODY_BOTTOM))
        return FALSE ;
    /* The close button keeps its corner. */
    return ((y > TITLE_BOTTOM + 1) || (x < CLOSE_LEFT)) ? TRUE : FALSE ;
}

/* The attribute under a click on the body of the panel, or none. */
static int IAttributeAt(T_word16 x, T_word16 y)
{
    int row = -1 ;

    if (G_card >= 0)
        return -1 ;
    if (G_page == PAGE_SHEET) {
        if ((x >= SHEET_NAMES_LEFT) && (y >= SHEET_FIRST_Y))
            row = (y - SHEET_FIRST_Y) / SHEET_STEP ;
    } else if ((G_page == PAGE_ATTRIBUTES) && (y >= FIRST_LINE_Y)) {
        row = (y - FIRST_LINE_Y) / LIST_STEP ;
    }
    return (row < NUM_CARDS) ? row : -1 ;
}

T_void StatsUIClick(T_word16 x, T_word16 y)
{
    E_Boolean back ;

    if (!StatsUIIsAt(x, y))
        return ;
    back = ((y <= TITLE_BOTTOM) && (x <= BACK_RIGHT)) ? TRUE : FALSE ;
    if ((y <= TITLE_BOTTOM) && !back && (x < NEXT_LEFT))
        return ;                            /* the title itself */

    if (G_card >= 0) {
        /* The arrows go through the cards; a click on one leaves it. */
        if (y <= TITLE_BOTTOM)
            G_card = (G_card + (back ? NUM_CARDS - 1 : 1)) % NUM_CARDS ;
        else
            G_card = -1 ;
    } else if ((y > TITLE_BOTTOM) && (IAttributeAt(x, y) >= 0)) {
        G_card = IAttributeAt(x, y) ;
        StatsUIDraw() ;
        return ;
    } else {
        G_page = (E_page)((G_page + (back ? PAGE_COUNT - 1 : 1)) % PAGE_COUNT) ;
    }
    /* The sheet is the original's panel, drawn afresh. */
    if (!StatsUIShowsDetails())
        BannerOpenForm(BANNER_FORM_STATISTICS) ;
    StatsUIDraw() ;
}

T_void StatsUIFinish(T_void)
{
    if (G_p_font != NULL) {
        ResourceUnlock(G_fontResource) ;
        ResourceUnfind(G_fontResource) ;
        ResourceClose(G_fontFile) ;
        G_p_font = NULL ;
    }
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  STATSUI.C
 *-------------------------------------------------------------------------*/
