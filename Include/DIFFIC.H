/****************************************************************************/
/*    FILE:  DIFFIC.H                                                       */
/****************************************************************************/
/* Optional difficulty levels.  Normal is the original game; the others make
   the monsters tougher and more numerous and pay for it with experience and
   quest gold. */
#ifndef _DIFFIC_H_
#define _DIFFIC_H_

#include "GENERAL.H"

typedef enum {
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD,
    DIFFICULTY_EXPERT,
    DIFFICULTY_BRUTAL,
    DIFFICULTY_TORMENT_1,           /* and the nine that follow */
    DIFFICULTY_TORMENT_10 = DIFFICULTY_TORMENT_1 + 9,
    DIFFICULTY_COUNT
} E_difficulty ;

T_void DifficultySet(T_word16 level) ;
E_difficulty DifficultyGet(T_void) ;

/* Short name for a button, and one line saying what the level does. */
const char *DifficultyName(T_word16 level) ;
const char *DifficultyDescription(T_word16 level) ;
/* The same in fewer letters, to fit the message bar of the town. */
const char *DifficultySummary(T_word16 level) ;

/* Damage the player is about to take. */
T_word16 DifficultyDamageTaken(T_word16 amount) ;

/* Set while the damage to the player comes from a fall, lava and the like. */
T_void DifficultyEnvironment(E_Boolean isEnvironment) ;
E_Boolean DifficultyIsEnvironment(T_void) ;

/* Health a creature gets back, and how long it waits between actions. */
T_word16 DifficultyCreatureRegen(T_word16 rate, T_word16 *p_carry) ;
T_word32 DifficultyCreatureUpdateTime(T_word32 time) ;

/* How many monsters there should be, as a % of the original's. */
T_word16 DifficultyMonsters(T_void) ;

/* Damage a creature is about to take from the player. */
T_word32 DifficultyDamageDealt(T_word32 amount) ;

/* Experience about to be gained.  Losses are not changed. */
T_sword32 DifficultyExperience(T_sword32 amount) ;

/* Extra gold on top of a quest's reward. */
T_word16 DifficultyGoldBonus(T_word16 reward) ;

#endif
