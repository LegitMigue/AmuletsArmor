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

/* What the active character has earned, kept beside it (CHDATAnn.P).
   Up to Brutal every level is open; each Torment opens by finishing a mission
   in the level just before it. */
T_word16 DifficultyHighestOpen(T_void) ;
/* Lowers the level chosen to one that is open. */
T_void DifficultyKeepOpen(T_void) ;
/* A mission is being started from the town, or taken up again. */
T_void DifficultyMissionBegin(T_word16 adventure, E_Boolean fromStart) ;
/* Back in the town: what is chosen now has nothing to do with it. */
T_void DifficultyMissionLeave(T_void) ;
/* The level a mission finished now counts as: the lowest used in it. */
T_word16 DifficultyMissionLevel(T_void) ;
/* A mission has been finished.  TRUE if that opened a level. */
E_Boolean DifficultyMissionDone(T_void) ;
/* The highest difficulty whose new objects the store may sell, 0 for none:
   the one the last mission finished counted as. */
T_word16 DifficultyShopLevel(T_void) ;
/* The same until another mission is finished. */
T_word32 DifficultyShopSeed(T_void) ;
/* Missions finished, the last one whose offers the store has, and the seed
   of the offers of one of them. */
T_word32 DifficultyShopMissions(T_void) ;
T_word32 DifficultyShopStocked(T_void) ;
T_void DifficultyShopSetStocked(T_word32 missions) ;
T_word32 DifficultyShopSeedFor(T_word32 missions) ;
/* Offers stay until bought; past the most kept, the oldest goes and is
   returned, 0 if none. */
T_word16 DifficultyShopKeep(T_word16 objectType) ;
T_word16 DifficultyShopOffer(T_word16 index) ;     /* 0 past the last */
T_void DifficultyShopBought(T_word16 objectType) ;
E_Boolean DifficultyShopWasBought(T_word16 objectType) ;

T_void DifficultyProgressReset(T_void) ;
T_void DifficultyProgressWrite(const T_byte8 *filename) ;
T_void DifficultyProgressRead(const T_byte8 *filename) ;
T_void DifficultyProgressRemove(const T_byte8 *filename) ;

#endif
