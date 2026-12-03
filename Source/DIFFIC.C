/*-------------------------------------------------------------------------*
 * File:  DIFFIC.C
 *-------------------------------------------------------------------------*/
/**
 * Optional difficulty levels.  Everything here is a percentage of what the
 * original game does, so Normal changes nothing.  To rebalance, change the
 * table (see plan/JUGABILIDAD.md).
 *
 * @addtogroup DIFFIC
 * @brief Difficulty levels
 * @{
 *
 *<!-----------------------------------------------------------------------*/
#include <stdio.h>
#include "DIFFIC.H"

/* StatsChangePlayerHealth takes the damage as a signed 16 bit number. */
#define MAX_DAMAGE_TAKEN 32767

typedef struct {
    const char *name ;
    const char *description ;
    T_word16 damageTaken ;      /* % of the damage the player takes */
    T_word16 toughness ;        /* % of a monster's health */
    T_word16 monsters ;         /* % of the number of monsters */
    T_word16 speed ;            /* % of how fast monsters act */
    T_word16 experience ;       /* % of the experience of each blow */
    T_word16 questGold ;        /* % of the gold paid for a quest */
} T_difficultyLevel ;

static const T_difficultyLevel G_levels[DIFFICULTY_COUNT] = {
/*                                        taken tough  many speed    XP  gold */
    { "NORMAL", "The original game.",
                                           100,   100, 100,  100,  100,  100 },
    { "HARD", "Damage x1.35, health x1.3. XP x1.5, gold x1.25.",
                                           135,   130, 100,  100,  150,  125 },
    { "EXPERT", "Damage x1.75, health x1.7, monsters x1.25. XP x2.",
                                           175,   170, 125,  100,  200,  150 },
    { "BRUTAL", "Damage x2.5, health x2, monsters x1.5. XP x3.",
                                           250,   200, 150,  105,  300,  200 },
    { "TORMENT I", "Damage x3, health x3, monsters x2. XP x4.",
                                           300,   300, 200,  110,  400,  250 },
    { "TORMENT II", "Damage x3.6, health x4.5, monsters x2. XP x5.",
                                           360,   450, 200,  113,  500,  300 },
    { "TORMENT III", "Damage x4.3, health x6.5, monsters x2.5. XP x6.5.",
                                           430,   650, 250,  116,  650,  350 },
    { "TORMENT IV", "Damage x5.2, health x9, monsters x2.5. XP x8.",
                                           520,   900, 250,  120,  800,  400 },
    { "TORMENT V", "Damage x6.2, health x13, monsters x3. XP x10.",
                                           620,  1300, 300,  123, 1000,  450 },
    { "TORMENT VI", "Damage x7.5, health x18, monsters x3. XP x13.",
                                           750,  1800, 300,  126, 1300,  500 },
    { "TORMENT VII", "Damage x9, health x25, monsters x3.5. XP x16.",
                                           900,  2500, 350,  130, 1600,  550 },
    { "TORMENT VIII", "Damage x11, health x35, monsters x3.5. XP x20.",
                                          1100,  3500, 350,  133, 2000,  600 },
    { "TORMENT IX", "Damage x13.5, health x50, monsters x4. XP x26.",
                                          1350,  5000, 400,  136, 2600,  650 },
    { "TORMENT X", "Damage x16, health x70, monsters x4. XP x32.",
                                          1600,  7000, 400,  140, 3200,  700 },
} ;

/* Falls, lava and the like grow no further than this. */
#define MAX_ENVIRONMENT_DAMAGE 250

static E_Boolean G_environment = FALSE ;

static T_word16 G_level = DIFFICULTY_NORMAL ;

static const T_difficultyLevel *ILevel(T_word16 level)
{
    return G_levels + ((level < DIFFICULTY_COUNT) ? level : DIFFICULTY_NORMAL) ;
}

T_void DifficultySet(T_word16 level)
{
    G_level = (level < DIFFICULTY_COUNT) ? level : DIFFICULTY_NORMAL ;
}

E_difficulty DifficultyGet(T_void)
{
    return (E_difficulty)G_level ;
}

const char *DifficultyName(T_word16 level)
{
    return ILevel(level)->name ;
}

const char *DifficultyDescription(T_word16 level)
{
    return ILevel(level)->description ;
}

const char *DifficultySummary(T_word16 level)
{
    static char text[64] ;
    const T_difficultyLevel *p_level = ILevel(level) ;

    if ((level == DIFFICULTY_NORMAL) || (level >= DIFFICULTY_COUNT))
        return p_level->description ;
    sprintf(text, "Dmg x%g HP x%g Foes x%g XP x%g",
            p_level->damageTaken / 100.0, p_level->toughness / 100.0,
            p_level->monsters / 100.0, p_level->experience / 100.0) ;
    return text ;
}

T_void DifficultyEnvironment(E_Boolean isEnvironment)
{
    G_environment = isEnvironment ;
}

E_Boolean DifficultyIsEnvironment(T_void)
{
    return G_environment ;
}

T_word16 DifficultyDamageTaken(T_word16 amount)
{
    T_word32 scaled ;
    T_word32 percent = ILevel(G_level)->damageTaken ;

    if (G_level == DIFFICULTY_NORMAL)
        return amount ;
    if (G_environment && (percent > MAX_ENVIRONMENT_DAMAGE))
        percent = MAX_ENVIRONMENT_DAMAGE ;
    scaled = ((T_word32)amount * percent) / 100 ;
    if (scaled > MAX_DAMAGE_TAKEN)
        scaled = MAX_DAMAGE_TAKEN ;
    return (T_word16)scaled ;
}

T_word32 DifficultyDamageDealt(T_word32 amount)
{
    T_word32 toughness = ILevel(G_level)->toughness ;
    T_word32 scaled ;

    /* In two parts, so that no amount overflows. */
    scaled = (amount / toughness) * 100 +
             ((amount % toughness) * 100) / toughness ;
    /* A hit that did something still does. */
    if ((scaled == 0) && (amount != 0))
        scaled = 1 ;
    return scaled ;
}

T_word16 DifficultyCreatureRegen(T_word16 rate, T_word16 *p_carry)
{
    T_word32 toughness = ILevel(G_level)->toughness ;
    T_word32 total = (T_word32)rate * 100 + *p_carry ;

    /* Health is counted in the original's units, so what comes back on its
       own shrinks like the blows do. */
    *p_carry = (T_word16)(total % toughness) ;
    return (T_word16)(total / toughness) ;
}

T_word32 DifficultyCreatureUpdateTime(T_word32 time)
{
    return (time * 100) / ILevel(G_level)->speed ;
}

T_word16 DifficultyMonsters(T_void)
{
    return ILevel(G_level)->monsters ;
}

T_sword32 DifficultyExperience(T_sword32 amount)
{
    T_word32 percent = ILevel(G_level)->experience ;
    T_word32 whole, scaled ;

    if (amount <= 0)
        return amount ;
    whole = (T_word32)amount / 100 ;
    if (whole >= 0x7FFFFFFFUL / percent)
        return 0x7FFFFFFFL ;
    scaled = whole * percent + (((T_word32)amount % 100) * percent) / 100 ;
    return (T_sword32)scaled ;
}

T_word16 DifficultyGoldBonus(T_word16 reward)
{
    return (T_word16)(((T_word32)reward * (ILevel(G_level)->questGold - 100)) / 100) ;
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  DIFFIC.C
 *-------------------------------------------------------------------------*/
