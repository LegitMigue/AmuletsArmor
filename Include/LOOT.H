/****************************************************************************/
/*    FILE:  LOOT.H                                                         */
/****************************************************************************/
/* The items of the Torment difficulties.  Each has a type number of its own
   and borrows the pictures of an item of the game, so nothing is added to the
   data files. */
#ifndef _LOOT_H_
#define _LOOT_H_

#include "EQUIP.H"
#include "GENERAL.H"

E_Boolean LootIsNew(T_word16 objectType) ;

/* Whose pictures and size to load for an object number (without its colour):
   itself, unless it is a new item. */
T_word16 LootArtType(T_word16 objectNumber) ;

/* The item whose description the game should read for this one: the type
   itself, unless it is a new item. */
T_word16 LootModelType(T_word16 objectType) ;

/* Turns the model's description into the new item's. */
T_void LootAdjustDescription(
           T_word16 objectType,
           T_equipItemDescription *p_desc) ;

/* What a new item is called, what it gives, and its price.  The texts are
   overwritten by the next call. */
const char *LootName(T_word16 objectType) ;
const char *LootNumbers(T_word16 objectType) ;
T_word16 LootValue(T_word16 objectType) ;

/* The power of a new crossbow, 0 for anything else. */
/* Special properties an object can have besides those that add to a skill. */
#define LOOT_THORNS         200     /* % of its health an attacker loses */
#define LOOT_BURST          201     /* % of a dead monster's health that those
                                       beside it lose */

/* How much an object has of a special property: one of these two, or 100
   plus an E_skillEffect. */
T_word16 LootSpecial(T_word16 objectType, T_word16 special) ;
/* The place of a new object in the table. */
T_word16 LootIndex(T_word16 objectType) ;
/* A monster's chance of dropping an object as things stand, in a thousand. */
T_word32 LootDropChance(T_void) ;

T_word16 LootBowPower(T_word16 objectType) ;

/* Hit points of a strong monster: it drops three times as often. */
#define LOOT_BIG_MONSTER    10000

/* Where they come from, on Torment only. */
T_void LootMonsterDied(
           T_word16 hitPoints,
           T_sword16 x,
           T_sword16 y,
           T_sword16 z) ;
T_void LootLevelBegin(T_word32 mapNumber) ;
T_void LootStockStore(T_void) ;

#endif
