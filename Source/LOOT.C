/*-------------------------------------------------------------------------*
 * File:  LOOT.C
 *-------------------------------------------------------------------------*/
/**
 * The items of the Torment difficulties.  To add one, add a line to the end of
 * LOOTDATA.H (see plan/OBJETOS_TORMENT.md).
 * Each Torment level opens the items of its tier and keeps those of the levels below.
 *
 * @addtogroup LOOT
 * @brief Torment items
 * @{
 *
 *<!-----------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include "CRELOGIC.H"
#include "DIFFIC.H"
#include "INVENTOR.H"
#include "EFFECT.H"
#include "LOOT.H"
#include "OBJECT.H"
#include "RANDOM.H"
#include "SKILLS.H"
#include "SERVER.H"
#include "STORE.H"

#define NUM_BONUSES         3
#define NUM_TIERS           10
#define STORE_OFFERS        6
#define FIRST_NUMBER        2000    /* no object of the game from here to 2999 */
#define REGEN_UNIT          50      /* of the game's, for each point shown */
#define BIG_MONSTER         10000       /* hit points; drops three times as often */

typedef enum {
    KIND_WEAPON,            /* power is the damage value */
    KIND_ARMOR,             /* power is the armour value, 100 at most */
    KIND_JEWEL,             /* ring or amulet: only the bonuses */
    KIND_BOW                /* a crossbow; power is what its bolts grow by */
} E_lootKind ;

typedef struct {
    T_byte8 effect ;        /* PLAYER_EFFECT_..., 0 for none */
    T_word16 power ;
} T_bonus ;

typedef struct {
    T_byte8 tier ;          /* the Torment level that first gives it */
    T_word16 art ;          /* whose pictures it has */
    T_byte8 colour ;        /* 0 to 13 */
    T_word16 model ;        /* whose description it starts from */
    T_byte8 kind ;
    T_byte8 power ;
    T_word16 value ;        /* in copper */
    const char *name ;
    T_bonus bonus[NUM_BONUSES] ;
} T_lootItem ;

#define STR(n)      { PLAYER_EFFECT_STRENGTH_MOD, n }
#define ACC(n)      { PLAYER_EFFECT_ACCURACY_MOD, n }
#define SPD(n)      { PLAYER_EFFECT_SPEED_MOD, n }
#define CON(n)      { PLAYER_EFFECT_CONSTITUTION_MOD, n }
#define MAG(n)      { PLAYER_EFFECT_MAGIC_MOD, n }
#define STL(n)      { PLAYER_EFFECT_STEALTH_MOD, n }
#define HREG(n)     { PLAYER_EFFECT_HEALTH_REGEN_MOD, (n)*REGEN_UNIT }
#define MREG(n)     { PLAYER_EFFECT_MANA_REGEN_MOD, (n)*REGEN_UNIT }
#define SHIELD(n)   { PLAYER_EFFECT_SHIELD, n }
#define FIRE        { PLAYER_EFFECT_FIRE_ATTACK, 1 }
#define POISON      { PLAYER_EFFECT_POISON_ATTACK, 1 }
#define SHOCK       { PLAYER_EFFECT_ELECTRICITY_ATTACK, 1 }
#define PIERCE      { PLAYER_EFFECT_PIERCING_ATTACK, 1 }
#define ACID        { PLAYER_EFFECT_ACID_ATTACK, 1 }
#define RFIRE       { PLAYER_EFFECT_RESIST_FIRE, 1 }
#define RPOISON     { PLAYER_EFFECT_RESIST_POISON, 1 }
#define RSHOCK      { PLAYER_EFFECT_RESIST_ELECTRICITY, 1 }
#define RACID       { PLAYER_EFFECT_RESIST_ACID, 1 }

static const T_lootItem G_items[] = {
#include "LOOTDATA.H"
} ;

#define NUM_ITEMS ((T_word16)(sizeof(G_items) / sizeof(G_items[0])))

/* The object type of the item at a place in the table. */
#define ITEM_TYPE(i) \
    ((T_word16)((FIRST_NUMBER + (i)) | ((T_word16)G_items[i].colour << 12)))

static const T_lootItem *IFindNumber(T_word16 objectType)
{
    T_word16 number = objectType & OBJECT_TYPE_BASIC_MASK ;

    if ((number < FIRST_NUMBER) || (number >= FIRST_NUMBER + NUM_ITEMS))
        return NULL ;
    return G_items + (number - FIRST_NUMBER) ;
}

static const T_lootItem *IFind(T_word16 objectType)
{
    const T_lootItem *p_item = IFindNumber(objectType) ;

    if ((p_item == NULL) || ((objectType >> 12) != p_item->colour))
        return NULL ;
    return p_item ;
}

T_word16 LootArtType(T_word16 objectNumber)
{
    const T_lootItem *p_item = IFindNumber(objectNumber) ;

    return (p_item != NULL) ? p_item->art : objectNumber ;
}

E_Boolean LootIsNew(T_word16 objectType)
{
    return (IFind(objectType) != NULL) ? TRUE : FALSE ;
}

T_word16 LootModelType(T_word16 objectType)
{
    const T_lootItem *p_item = IFind(objectType) ;

    return (p_item != NULL) ? p_item->model : objectType ;
}

static T_void IAddEffect(
                  T_equipItemDescription *p_desc,
                  T_word16 *p_slot,
                  T_byte8 trigger,
                  T_byte8 effect,
                  T_word16 first,
                  T_word16 second,
                  T_word16 third)
{
    T_word16 slot = *p_slot ;

    if (slot >= MAX_ITEM_EFFECTS)
        return ;
    p_desc->effectTriggerOn[slot] = trigger ;
    p_desc->effectType[slot] = effect ;
    p_desc->effectData[slot][0] = first ;
    p_desc->effectData[slot][1] = second ;
    p_desc->effectData[slot][2] = third ;
    *p_slot = (T_word16)(slot + 1) ;
}

T_void LootAdjustDescription(
           T_word16 objectType,
           T_equipItemDescription *p_desc)
{
    const T_lootItem *p_item = IFind(objectType) ;
    T_word16 animation = 0, speed = 0 ;
    T_word16 slot = 0, i ;

    if (p_item == NULL)
        return ;

    /* Keep how the model is held and swung; drop everything else it does. */
    for (i=0; i<MAX_ITEM_EFFECTS; i++)
        if ((p_desc->effectType[i] == EFFECT_READY_WEAPON) &&
                (p_desc->effectTriggerOn[i] == EFFECT_TRIGGER_READY)) {
            animation = p_desc->effectData[i][0] ;
            speed = p_desc->effectData[i][2] ;
        }
    p_desc->unique = 0 ;
    if (p_item->kind == KIND_BOW) {
        /* A crossbow keeps what it does; the bonuses follow. */
        while ((slot < MAX_ITEM_EFFECTS) &&
                (p_desc->effectTriggerOn[slot] != EFFECT_TRIGGER_NONE))
            slot++ ;
    } else {
        memset(p_desc->effectTriggerOn, 0, sizeof(p_desc->effectTriggerOn)) ;
        memset(p_desc->effectType, 0, sizeof(p_desc->effectType)) ;
        memset(p_desc->effectData, 0, sizeof(p_desc->effectData)) ;
    }

    if (p_item->kind == KIND_WEAPON) {
        IAddEffect(p_desc, &slot, EFFECT_TRIGGER_READY, EFFECT_READY_WEAPON,
                animation, p_item->power, speed) ;
        IAddEffect(p_desc, &slot, EFFECT_TRIGGER_UNREADY, EFFECT_READY_WEAPON,
                0, 0, 0) ;
    } else if (p_item->kind == KIND_ARMOR) {
        IAddEffect(p_desc, &slot, EFFECT_TRIGGER_READY, EFFECT_SET_ARMOR,
                p_item->power, 0, 0) ;
        IAddEffect(p_desc, &slot, EFFECT_TRIGGER_UNREADY, EFFECT_SET_ARMOR,
                0, 0, 0) ;
    }

    for (i=0; i<NUM_BONUSES; i++)
        if (p_item->bonus[i].effect != 0) {
            IAddEffect(p_desc, &slot, EFFECT_TRIGGER_READY,
                    EFFECT_ADD_PLAYER_EFFECT, p_item->bonus[i].effect, 0,
                    p_item->bonus[i].power) ;
            IAddEffect(p_desc, &slot, EFFECT_TRIGGER_UNREADY,
                    EFFECT_REMOVE_PLAYER_EFFECT, p_item->bonus[i].effect, 0,
                    p_item->bonus[i].power) ;
        }
}

static const char *IBonusText(const T_bonus *p_bonus, char *p_text)
{
    static const struct {
        T_byte8 effect ;
        const char *format ;
    } words[] = {
        { PLAYER_EFFECT_STRENGTH_MOD,       "+%d str" },
        { PLAYER_EFFECT_ACCURACY_MOD,       "+%d acc" },
        { PLAYER_EFFECT_SPEED_MOD,          "+%d spd" },
        { PLAYER_EFFECT_CONSTITUTION_MOD,   "+%d con" },
        { PLAYER_EFFECT_MAGIC_MOD,          "+%d mag" },
        { PLAYER_EFFECT_STEALTH_MOD,        "+%d stl" },
        { PLAYER_EFFECT_HEALTH_REGEN_MOD,   "+%d regen" },
        { PLAYER_EFFECT_MANA_REGEN_MOD,     "+%d mregen" },
        { PLAYER_EFFECT_SHIELD,             "+%d shield" },
        { PLAYER_EFFECT_FIRE_ATTACK,        "fire" },
        { PLAYER_EFFECT_POISON_ATTACK,      "poison" },
        { PLAYER_EFFECT_ELECTRICITY_ATTACK, "shock" },
        { PLAYER_EFFECT_PIERCING_ATTACK,    "pierce" },
        { PLAYER_EFFECT_ACID_ATTACK,        "acid" },
        { PLAYER_EFFECT_RESIST_FIRE,        "res fire" },
        { PLAYER_EFFECT_RESIST_POISON,      "res poison" },
        { PLAYER_EFFECT_RESIST_ELECTRICITY, "res shock" },
        { PLAYER_EFFECT_RESIST_ACID,        "res acid" },
    } ;
    T_word16 i, shown = p_bonus->power ;

    if ((p_bonus->effect == PLAYER_EFFECT_HEALTH_REGEN_MOD) ||
            (p_bonus->effect == PLAYER_EFFECT_MANA_REGEN_MOD))
        shown /= REGEN_UNIT ;
    p_text[0] = '\0' ;
    for (i=0; i<sizeof(words)/sizeof(words[0]); i++)
        if (words[i].effect == p_bonus->effect)
            sprintf(p_text, words[i].format, shown) ;
    return p_text ;
}

const char *LootName(T_word16 objectType)
{
    static char name[48] ;
    const T_lootItem *p_item = IFind(objectType) ;

    if (p_item == NULL)
        return NULL ;
    sprintf(name, "%.47s", p_item->name) ;
    return name ;
}

const char *LootNumbers(T_word16 objectType)
{
    static char text[128] ;
    const T_lootItem *p_item = IFind(objectType) ;
    char bonus[24] ;
    const char *separator = "" ;
    T_word16 i ;

    if (p_item == NULL)
        return NULL ;
    strcpy(text, "[") ;
    if (p_item->kind == KIND_WEAPON) {
        /* As the game shows damage: half the value. */
        sprintf(text + strlen(text), "%d%s dmg", p_item->power / 2,
                (p_item->power & 1) ? ".5" : "") ;
        separator = ", " ;
    } else if (p_item->kind == KIND_ARMOR) {
        sprintf(text + strlen(text), "%d armor", p_item->power) ;
        separator = ", " ;
    } else if ((p_item->kind == KIND_BOW) && (p_item->power > 20)) {
        sprintf(text + strlen(text), "bolts x%d.%d", p_item->power / 20,
                (p_item->power % 20) / 2) ;
        separator = ", " ;
    }
    for (i=0; i<NUM_BONUSES; i++)
        if (p_item->bonus[i].effect != 0) {
            sprintf(text + strlen(text), "%s%s", separator,
                    IBonusText(p_item->bonus + i, bonus)) ;
            separator = ", " ;
        }
    strcat(text, "]") ;
    return text ;
}

T_word16 LootBowPower(T_word16 objectType)
{
    const T_lootItem *p_item = IFind(objectType) ;

    return ((p_item != NULL) && (p_item->kind == KIND_BOW)) ?
            p_item->power : 0 ;
}

T_word16 LootValue(T_word16 objectType)
{
    const T_lootItem *p_item = IFind(objectType) ;

    return (p_item != NULL) ? p_item->value : 0 ;
}

/* The Torment level being played, 0 below Torment. */
static T_word16 ITier(T_void)
{
    T_word16 level = (T_word16)DifficultyGet() ;

    if (level < DIFFICULTY_TORMENT_1)
        return 0 ;
    level = (T_word16)(level - DIFFICULTY_TORMENT_1 + 1) ;
    return (level > NUM_TIERS) ? NUM_TIERS : level ;
}

/* One of the items open up to a tier, half the time one of the tier itself. */
static T_word16 IPick(T_word16 tier)
{
    T_word16 wanted, i, count = 0, chosen ;

    wanted = (RandomValue() & 1) ? tier :
            (T_word16)(1 + RandomValue() % tier) ;
    for (i=0; i<NUM_ITEMS; i++)
        if (G_items[i].tier == wanted)
            count++ ;
    if (count == 0)
        return ITEM_TYPE(0) ;
    chosen = (T_word16)(RandomValue() % count) ;
    for (i=0; i<NUM_ITEMS; i++)
        if ((G_items[i].tier == wanted) && (chosen-- == 0))
            break ;
    return ITEM_TYPE(i) ;
}

T_void LootMonsterDied(
           T_word16 hitPoints,
           T_sword16 x,
           T_sword16 y,
           T_sword16 z)
{
    T_word16 tier = ITier() ;
    T_word16 chance ;

    if (tier == 0)
        return ;
    chance = (T_word16)(25 + 5 * tier) ;        /* in a thousand */
    if (hitPoints >= BIG_MONSTER)
        chance *= 3 ;
    chance = (T_word16)SkillsRaised(chance, SKILL_LOOT) ;
    if ((RandomValue() % 1000) < chance)
        ServerCreateObjectGlobal(IPick(tier), x, y, z) ;
}

T_void LootScatter(T_void)
{
    T_word16 tier = ITier() ;
    T_word16 count = 0, wanted, i, chosen ;
    T_3dObject *p_obj ;

    if (tier == 0)
        return ;
    for (p_obj = ObjectsGetFirst(); p_obj; p_obj = ObjectGetNext(p_obj))
        if (CreatureTypeIsMonster(ObjectGetType(p_obj)))
            count++ ;
    if (count == 0)
        return ;

    /* Left where a monster stands, which is somewhere that can be reached. */
    wanted = (T_word16)(2 + tier / 3) ;
    for (i=0; i<wanted; i++) {
        chosen = (T_word16)(RandomValue() % count) ;
        for (p_obj = ObjectsGetFirst(); p_obj; p_obj = ObjectGetNext(p_obj))
            if (CreatureTypeIsMonster(ObjectGetType(p_obj)) &&
                    (chosen-- == 0))
                break ;
        if (p_obj != NULL)
            ServerCreateObjectGlobal(IPick(tier), ObjectGetX16(p_obj),
                    ObjectGetY16(p_obj), ObjectGetZ16(p_obj)) ;
    }
}

/* The store's own throws of the dice, which come out the same until the
   next mission is finished. */
static T_word32 IThrow(T_word32 *p_state)
{
    T_word32 x = *p_state ;

    x ^= x << 13 ;
    x ^= x >> 17 ;
    x ^= x << 5 ;
    *p_state = x ;
    return x >> 8 ;
}

T_void LootStockStore(T_void)
{
    T_word16 tier = DifficultyShopTier() ;
    T_word32 state = DifficultyShopSeed() ;
    T_word16 offers = 0, tries, wanted, i, count, chosen, type ;

    if (tier == 0)
        return ;
    for (tries=0; (tries<200) && (offers<STORE_OFFERS); tries++) {
        wanted = (IThrow(&state) & 1) ? tier :
                (T_word16)(1 + IThrow(&state) % tier) ;
        for (i=0, count=0; i<NUM_ITEMS; i++)
            if (G_items[i].tier == wanted)
                count++ ;
        if (count == 0)
            continue ;
        chosen = (T_word16)(IThrow(&state) % count) ;
        for (i=0; i<NUM_ITEMS; i++)
            if ((G_items[i].tier == wanted) && (chosen-- == 0))
                break ;
        type = ITEM_TYPE(i) ;
        if (InventoryHasItem(INVENTORY_STORE, type))
            continue ;
        /* The store drops what the character cannot use. */
        StoreAddItem(type, 1) ;
        if (!InventoryHasItem(INVENTORY_STORE, type))
            continue ;
        offers++ ;
        /* One bought leaves its place empty. */
        if (DifficultyShopWasBought(type))
            InventoryRemoveObjectFromInventory(INVENTORY_STORE, type, 1) ;
    }
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  LOOT.C
 *-------------------------------------------------------------------------*/
