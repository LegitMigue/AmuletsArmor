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
#include "DIFFIC.H"

/* StatsChangePlayerHealth takes the damage as a signed 16 bit number. */
#define MAX_DAMAGE_TAKEN 32767

typedef struct {
    const char *name ;
    const char *description ;
    T_word16 damageTaken ;      /* % of the damage the player takes */
    T_word16 damageDealt ;      /* % of the player's damage on creatures */
    T_word16 experience ;       /* % of the experience gained */
    T_word16 questGold ;        /* % of the gold paid for a quest */
} T_difficultyLevel ;

static const T_difficultyLevel G_levels[DIFFICULTY_COUNT] = {
    { "NORMAL", "The original game.",
      100, 100, 100, 100 },
    { "HARD", "Monsters: damage +35%, health x1.3. XP x1.5, quest gold +25%.",
      135, 75, 150, 125 },
    { "EXPERT", "Monsters: damage +75%, health x1.7. XP x2, quest gold +50%.",
      175, 60, 200, 150 },
    { "BRUTAL", "Monsters: damage x2.5, health x2. XP x3, quest gold x2.",
      250, 50, 300, 200 },
} ;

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

T_word16 DifficultyDamageTaken(T_word16 amount)
{
    T_word32 scaled ;

    if (G_level == DIFFICULTY_NORMAL)
        return amount ;
    scaled = ((T_word32)amount * ILevel(G_level)->damageTaken) / 100 ;
    if (scaled > MAX_DAMAGE_TAKEN)
        scaled = MAX_DAMAGE_TAKEN ;
    return (T_word16)scaled ;
}

T_word32 DifficultyDamageDealt(T_word32 amount)
{
    T_word32 percent = ILevel(G_level)->damageDealt ;
    T_word32 scaled ;

    /* In two parts, so that no amount overflows. */
    scaled = (amount / 100) * percent + ((amount % 100) * percent) / 100 ;
    /* A hit that did something still does. */
    if ((scaled == 0) && (amount != 0))
        scaled = 1 ;
    return scaled ;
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
