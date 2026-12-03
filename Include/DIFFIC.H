/****************************************************************************/
/*    FILE:  DIFFIC.H                                                       */
/****************************************************************************/
/* Optional difficulty levels.  Normal is the original game; the others make
   the monsters tougher and pay for it with experience and quest gold. */
#ifndef _DIFFIC_H_
#define _DIFFIC_H_

#include "GENERAL.H"

typedef enum {
    DIFFICULTY_NORMAL,
    DIFFICULTY_HARD,
    DIFFICULTY_EXPERT,
    DIFFICULTY_BRUTAL,
    DIFFICULTY_COUNT
} E_difficulty ;

T_void DifficultySet(T_word16 level) ;
E_difficulty DifficultyGet(T_void) ;

/* Short name for a button, and one line saying what the level does. */
const char *DifficultyName(T_word16 level) ;
const char *DifficultyDescription(T_word16 level) ;

/* Damage the player is about to take. */
T_word16 DifficultyDamageTaken(T_word16 amount) ;

/* Damage a creature is about to take from the player. */
T_word32 DifficultyDamageDealt(T_word32 amount) ;

/* Experience about to be gained.  Losses are not changed. */
T_sword32 DifficultyExperience(T_sword32 amount) ;

/* Extra gold on top of a quest's reward. */
T_word16 DifficultyGoldBonus(T_word16 reward) ;

#endif
