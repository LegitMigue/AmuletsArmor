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
#include "SKILLS.H"
#include "SERVER.H"
#include "STATS.H"
#include "STORE.H"

#define NUM_BONUSES         3
#define NUM_TIERS           10
/* A table entry's tier is its Torment level, or one of these. */
#define HARD_ITEMS          101
#define EXPERT_ITEMS        102
#define BRUTAL_ITEMS        103
#define STORE_OFFERS        2       /* at most; there is always one */
#define FIRST_NUMBER        2000    /* no object of the game from here to 2999 */
#define REGEN_UNIT          50      /* of the game's, for each point shown */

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
    T_byte8 tier ;          /* the difficulty that first gives it */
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
/* Special properties.  They are not effects of the game: they add to what the
   skills of the same kind give, or are two that only objects have. */
#define SKILL_BONUS         100     /* plus an E_skillEffect */
#define LEECH(n)    { SKILL_BONUS + SKILL_LIFE_ON_HIT, n }     /* thousandths */
#define REAP(n)     { SKILL_BONUS + SKILL_LIFE_ON_KILL, n }    /* thousandths */
#define SIPHON(n)   { SKILL_BONUS + SKILL_MANA_ON_KILL, n }    /* thousandths */
#define KEEN(n)     { SKILL_BONUS + SKILL_CRITICAL_CHANCE, n }
#define EXECUTE(n)  { SKILL_BONUS + SKILL_FINISHING_DAMAGE, n }
#define AMBUSH(n)   { SKILL_BONUS + SKILL_OPENING_DAMAGE, n }
#define SPELLCRIT(n) { SKILL_BONUS + SKILL_SPELL_CRITICAL, n }
#define EVADE(n)    { SKILL_BONUS + SKILL_DODGE, n }
#define WARDMANA(n) { SKILL_BONUS + SKILL_MANA_SHIELD, n }
#define FURY(n)     { SKILL_BONUS + SKILL_RAGE, n }
#define GREED(n)    { SKILL_BONUS + SKILL_GOLD, n }
#define FORTUNE(n)  { SKILL_BONUS + SKILL_LOOT, n }
#define LORE(n)     { SKILL_BONUS + SKILL_EXPERIENCE, n }
#define THRIFT(n)   { SKILL_BONUS + SKILL_SAVE_BOLT, n }
#define THORNS(n)   { LOOT_THORNS, n }
#define BURST(n)    { LOOT_BURST, n }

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

T_word16 LootIndex(T_word16 objectType)
{
    return (T_word16)((objectType & OBJECT_TYPE_BASIC_MASK) - FIRST_NUMBER) ;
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
        if ((p_item->bonus[i].effect != 0) &&
                (p_item->bonus[i].effect < SKILL_BONUS)) {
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
        { SKILL_BONUS + SKILL_CRITICAL_CHANCE,  "+%d%% crit" },
        { SKILL_BONUS + SKILL_FINISHING_DAMAGE, "+%d%% finishing" },
        { SKILL_BONUS + SKILL_OPENING_DAMAGE,   "+%d%% opening" },
        { SKILL_BONUS + SKILL_SPELL_CRITICAL,   "%d%% spell crit" },
        { SKILL_BONUS + SKILL_DODGE,            "%d%% dodge" },
        { SKILL_BONUS + SKILL_MANA_SHIELD,      "%d%% mana skin" },
        { SKILL_BONUS + SKILL_RAGE,             "+%d%% rage" },
        { SKILL_BONUS + SKILL_GOLD,             "+%d%% gold" },
        { SKILL_BONUS + SKILL_LOOT,             "+%d%% finds" },
        { SKILL_BONUS + SKILL_EXPERIENCE,       "+%d%% exp" },
        { SKILL_BONUS + SKILL_SAVE_BOLT,        "%d%% save bolt" },
        { LOOT_THORNS,                          "%d%% thorns" },
        { LOOT_BURST,                           "%d%% burst" },
    } ;
    T_word16 i, shown = p_bonus->power ;

    if ((p_bonus->effect == PLAYER_EFFECT_HEALTH_REGEN_MOD) ||
            (p_bonus->effect == PLAYER_EFFECT_MANA_REGEN_MOD))
        shown /= REGEN_UNIT ;
    p_text[0] = '\0' ;
    /* these are kept in thousandths */
    if ((p_bonus->effect == SKILL_BONUS + SKILL_LIFE_ON_HIT) ||
            (p_bonus->effect == SKILL_BONUS + SKILL_LIFE_ON_KILL) ||
            (p_bonus->effect == SKILL_BONUS + SKILL_MANA_ON_KILL))
        sprintf(p_text, "%d.%d%% %s", shown / 10, shown % 10,
                (p_bonus->effect == SKILL_BONUS + SKILL_LIFE_ON_HIT) ?
                        "leech" :
                (p_bonus->effect == SKILL_BONUS + SKILL_LIFE_ON_KILL) ?
                        "life/kill" : "mana/kill") ;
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

T_word16 LootSpecial(T_word16 objectType, T_word16 special)
{
    const T_lootItem *p_item = IFind(objectType) ;
    T_word16 sum = 0 ;
    T_word16 i ;

    if (p_item != NULL)
        for (i=0; i<NUM_BONUSES; i++)
            if (p_item->bonus[i].effect == special)
                sum = (T_word16)(sum + p_item->bonus[i].power) ;
    return sum ;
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

/* Objects are ranked like the difficulties: 1 Hard, 2 Expert, 3 Brutal,
   4 Torment I and so on.  0 is Normal, which has none. */
static T_word16 ILevelOf(T_word16 index)
{
    T_word16 tier = G_items[index].tier ;

    return (T_word16)((tier >= HARD_ITEMS) ?
            tier - HARD_ITEMS + DIFFICULTY_HARD :
            tier - 1 + DIFFICULTY_TORMENT_1) ;
}

static T_word16 IPlayed(T_void)
{
    return (T_word16)DifficultyGet() ;
}

/* A monster's chance of dropping one, in a thousand. */
static T_word16 IChance(T_word16 level)
{
    if (level == DIFFICULTY_NORMAL)
        return 0 ;
    if (level < DIFFICULTY_TORMENT_1)
        return (T_word16)(6 + 6 * level) ;
    return (T_word16)(30 + 6 * (level - DIFFICULTY_TORMENT_1 + 1)) ;
}

T_word32 LootDropChance(T_void)
{
    return SkillsRaised(IChance(IPlayed()), SKILL_LOOT) ;
}

/* Dice that come out the same from the same start. */
static T_word32 IThrow(T_word32 *p_state)
{
    T_word32 x = *p_state ;

    x ^= x << 13 ;
    x ^= x >> 17 ;
    x ^= x << 5 ;
    *p_state = x ;
    return x >> 8 ;
}

/* The drops have dice of their own: the game's are reset on entering every
   level, which gave every level the same items.  They start from the
   character, the level and the experience, which a level played changes. */
static T_word32 G_dice = 1 ;
/* How often each item has come out since the game was started. */
static T_word16 G_dropped[NUM_ITEMS] ;

static T_void ISeedDice(T_word32 mapNumber)
{
    T_word16 i ;

    G_dice = DifficultyShopSeed() ^ (mapNumber * 2654435761UL) ^
            ((T_word32)StatsGetPlayerExperience() * 2246822519UL) ;
    if (G_dice == 0)
        G_dice = 1 ;
    for (i=0; i<8; i++)
        IThrow(&G_dice) ;
}

static T_word32 IDice(T_void)
{
    return IThrow(&G_dice) ;
}

/* One of the items open up to a level, half the time one of the level
   itself.  None comes out again until the others of its level have. */
static T_word16 IPick(T_word16 level)
{
    T_word16 wanted, i, fewest = 0xFFFF, count = 0, chosen ;
    E_Boolean own ;

    own = (IDice() & 1) ? TRUE : FALSE ;
    /* skill can make more of the other half of the level too */
    if (!own && SkillsValue(SKILL_FINE_LOOT) &&
            (IDice() % 50 < SkillsValue(SKILL_FINE_LOOT)))
        own = TRUE ;
    wanted = own ? level : (T_word16)(1 + IDice() % level) ;
    for (i=0; i<NUM_ITEMS; i++)  {
        if ((ILevelOf(i) != wanted) || (G_dropped[i] > fewest))
            continue ;
        if (G_dropped[i] < fewest)  {
            fewest = G_dropped[i] ;
            count = 0 ;
        }
        count++ ;
    }
    if (count == 0)
        return ITEM_TYPE(0) ;
    chosen = (T_word16)(IDice() % count) ;
    for (i=0; i<NUM_ITEMS; i++)
        if ((ILevelOf(i) == wanted) && (G_dropped[i] == fewest) &&
                (chosen-- == 0))
            break ;
    G_dropped[i]++ ;
    return ITEM_TYPE(i) ;
}

T_void LootMonsterDied(
           T_word16 hitPoints,
           T_sword16 x,
           T_sword16 y,
           T_sword16 z)
{
    T_word16 level = IPlayed() ;
    T_word32 chance ;

    if (level == DIFFICULTY_NORMAL)
        return ;
    chance = IChance(level) ;
    if (hitPoints >= LOOT_BIG_MONSTER) {
        chance *= 3 ;
        chance = SkillsRaised(chance, SKILL_BIG_LOOT) ;
    }
    chance = SkillsRaised(chance, SKILL_LOOT) ;
    if ((IDice() % 1000) < chance) {
        ServerCreateObjectGlobal(IPick(level), x, y, z) ;
        if (SkillsValue(SKILL_DOUBLE_LOOT) &&
                (IDice() % 100 < SkillsValue(SKILL_DOUBLE_LOOT)))
            ServerCreateObjectGlobal(IPick(level), x, y, z) ;
    }
}

T_void LootLevelBegin(T_word32 mapNumber)
{
    ISeedDice(mapNumber) ;
}

/* What finishing a mission brings to the store: one or two new objects, and
   with skill one more. */
static T_void INewOffers(T_word16 level, T_word32 state, E_Boolean last)
{
    T_word16 offers = 0, tries, wanted, most, i, count, chosen, type ;

    /* The first throws of a seed are much alike from one to the next. */
    for (i=0; i<8; i++)
        IThrow(&state) ;
    most = (T_word16)(1 + IThrow(&state) % STORE_OFFERS) ;
    if (SkillsValue(SKILL_OFFERS) &&
            (IThrow(&state) % 100 < SkillsValue(SKILL_OFFERS)))
        most++ ;
    for (tries=0; (tries<200) && (offers<most); tries++) {
        wanted = (IThrow(&state) & 1) ? level :
                (T_word16)(1 + IThrow(&state) % level) ;
        for (i=0, count=0; i<NUM_ITEMS; i++)
            if (ILevelOf(i) == wanted)
                count++ ;
        if (count == 0)
            continue ;
        chosen = (T_word16)(IThrow(&state) % count) ;
        for (i=0; i<NUM_ITEMS; i++)
            if ((ILevelOf(i) == wanted) && (chosen-- == 0))
                break ;
        type = ITEM_TYPE(i) ;
        if (InventoryHasItem(INVENTORY_STORE, type))
            continue ;
        /* The store drops what the character cannot use. */
        StoreAddItem(type, 1) ;
        if (!InventoryHasItem(INVENTORY_STORE, type))
            continue ;
        offers++ ;
        /* Bought before offers were kept. */
        if (last && DifficultyShopWasBought(type))
            InventoryRemoveObjectFromInventory(INVENTORY_STORE, type, 1) ;
        else {
            T_word16 gone = DifficultyShopKeep(type) ;

            if (gone != 0)
                InventoryRemoveObjectFromInventory(INVENTORY_STORE, gone, 1) ;
        }
    }
}

T_void LootStockStore(T_void)
{
    T_word16 level = DifficultyShopLevel() ;
    T_word32 missions = DifficultyShopMissions() ;
    T_word32 mission = DifficultyShopStocked() ;
    T_word16 i, type ;

    /* What was kept is on sale whatever the last mission was. */
    for (i=0; (type = DifficultyShopOffer(i)) != 0; i++)
        if (LootIsNew(type) && !InventoryHasItem(INVENTORY_STORE, type))
            StoreAddItem(type, 1) ;
    /* A mission on Normal brings nothing. */
    if (level == 0) {
        DifficultyShopSetStocked(missions) ;
        return ;
    }
    /* Missions finished without a visit to the store bring theirs too. */
    if (missions > mission + 6)
        mission = missions - 6 ;
    while (mission < missions) {
        mission++ ;
        INewOffers(level, DifficultyShopSeedFor(mission),
                (mission == missions) ? TRUE : FALSE) ;
    }
    DifficultyShopSetStocked(missions) ;
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  LOOT.C
 *-------------------------------------------------------------------------*/
