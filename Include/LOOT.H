/****************************************************************************/
/*    FILE:  LOOT.H                                                         */
/****************************************************************************/
/* The items of the Torment difficulties.  Each reuses the pictures of an
   item of the game in a colour it does not come in, so it has a type number
   of its own and needs nothing added to the data files. */
#ifndef _LOOT_H_
#define _LOOT_H_

#include "EQUIP.H"
#include "GENERAL.H"

E_Boolean LootIsNew(T_word16 objectType) ;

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

/* Where they come from, on Torment only. */
T_void LootMonsterDied(
           T_word16 hitPoints,
           T_sword16 x,
           T_sword16 y,
           T_sword16 z) ;
T_void LootScatter(T_void) ;
T_void LootStockStore(T_void) ;

#endif
