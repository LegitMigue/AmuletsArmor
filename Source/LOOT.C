/*-------------------------------------------------------------------------*
 * File:  LOOT.C
 *-------------------------------------------------------------------------*/
/**
 * The items of the Torment difficulties.  To add one, add a line to the
 * table (see plan/EQUILIBRIO.md).  Each Torment level opens the items of its
 * tier and keeps those of the levels below.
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
#include "EFFECT.H"
#include "LOOT.H"
#include "OBJECT.H"
#include "RANDOM.H"
#include "SERVER.H"
#include "STORE.H"

#define NUM_BONUSES         3
#define NUM_TIERS           10
#define STORE_OFFERS        6
#define BIG_MONSTER         10000       /* hit points; drops three times as often */

typedef enum {
    KIND_WEAPON,            /* power is the damage value */
    KIND_ARMOR,             /* power is the armour value, 100 at most */
    KIND_JEWEL              /* ring or amulet: only the bonuses */
} E_lootKind ;

typedef struct {
    T_byte8 effect ;        /* PLAYER_EFFECT_..., 0 for none */
    T_word16 power ;
} T_bonus ;

typedef struct {
    T_byte8 tier ;          /* the Torment level that first gives it */
    T_word16 base ;         /* whose pictures it has */
    T_byte8 colour ;        /* 1 to 13, one the base does not come in */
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
#define HREG(n)     { PLAYER_EFFECT_HEALTH_REGEN_MOD, (n)*10 }
#define MREG(n)     { PLAYER_EFFECT_MANA_REGEN_MOD, (n)*10 }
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
 /* tier base col model  kind         power value  name */
    { 1, 212,  9, 212, KIND_WEAPON, 22, 12000, "Tormented Blade",       { STR(20) } },
    { 1, 215,  9, 215, KIND_WEAPON, 18, 11000, "Gravedigger's Shiv",    { PIERCE, SPD(15) } },
    { 1, 709, 12, 709, KIND_ARMOR,  82, 14000, "Penitent's Breastplate",{ CON(20) } },
    { 1, 408,  9, 408, KIND_JEWEL,   0, 12000, "Band of the Damned",    { STR(30), CON(15) } },

    { 2, 228,  9, 228, KIND_WEAPON, 26, 15000, "Headsman's Axe",        { ACC(30) } },
    { 2, 233,  8, 233, KIND_WEAPON, 24, 15000, "Staff of Cinders",      { MAG(40), FIRE } },
    { 2, 708, 12, 708, KIND_ARMOR,  84, 15000, "Warden's Helm",         { ACC(30) } },
    { 2, 602,  9, 602, KIND_JEWEL,   0, 18000, "Sigil of Haste",        { SPD(40), ACC(20) } },

    { 3, 221, 10, 221, KIND_WEAPON, 31, 19000, "Serpent's Tongue",      { POISON, SPD(30) } },
    { 3, 223,  8, 223, KIND_WEAPON, 27, 19000, "Gale Knife",            { SPD(55), ACC(25) } },
    { 3, 705, 12, 705, KIND_ARMOR,  70, 20000, "Mail of the Hunted",    { SPD(40), STL(40) } },
    { 3, 416,  9, 416, KIND_JEWEL,   0, 20000, "Ward of Embers",        { RFIRE, SHIELD(30), CON(30) } },

    { 4, 224,  9, 224, KIND_WEAPON, 36, 23000, "Thunderknell",          { SHOCK, STR(40) } },
    { 4, 219,  9, 219, KIND_WEAPON, 34, 23000, "Plague Crook",          { POISON, MAG(70) } },
    { 4, 701, 12, 701, KIND_ARMOR,  50, 22000, "Heretic's Jerkin",      { MAG(70), MREG(60) } },
    { 4, 600,  9, 602, KIND_JEWEL,   0, 26000, "Heart of the Mire",     { HREG(80), RPOISON, CON(40) } },

    { 5, 217,  8, 217, KIND_WEAPON, 42, 28000, "Oathbreaker",           { PIERCE, STR(60), ACC(40) } },
    { 5, 214, 11, 214, KIND_WEAPON, 38, 28000, "Hellspark",             { FIRE, SPD(70) } },
    { 5, 710, 12, 710, KIND_ARMOR,  90, 27000, "Gauntlet of Ruin",      { STR(70) } },
    { 5, 430,  9, 430, KIND_JEWEL,   0, 27000, "Ring of the Pursuer",   { SPD(90), STL(60) } },

    { 6, 232,  9, 232, KIND_WEAPON, 49, 33000, "Asnoth Reborn",         { MREG(90), STR(80) } },
    { 6, 225,  8, 225, KIND_WEAPON, 47, 33000, "Voidcaller",            { MAG(115), MREG(90), SHOCK } },
    { 6, 711, 12, 711, KIND_ARMOR,  93, 32000, "Legguards of Ash",      { CON(90), RFIRE } },
    { 6, 611,  9, 611, KIND_JEWEL,   0, 34000, "Eye of the Storm",      { ACC(115), RSHOCK, SPD(50) } },

    { 7, 226, 11, 226, KIND_WEAPON, 57, 39000, "Black Vindicator",      { SPD(100), ACC(100) } },
    { 7, 230,  9, 230, KIND_WEAPON, 53, 39000, "Wyrmfang",              { ACID, SPD(100), STL(80) } },
    { 7, 709, 13, 709, KIND_ARMOR,  96, 40000, "Carapace of the Pit",   { CON(140), RACID, HREG(80) } },
    { 7, 409,  9, 408, KIND_JEWEL,   0, 38000, "Titan Signet",          { STR(140), CON(70) } },

    { 8, 228, 11, 228, KIND_WEAPON, 66, 46000, "Worldsplitter",         { STR(170), FIRE } },
    { 8, 216,  8, 216, KIND_WEAPON, 62, 46000, "Soulreaver",            { PIERCE, STR(90), HREG(120) } },
    { 8, 705, 13, 705, KIND_ARMOR,  88, 45000, "Stormwoven Hauberk",    { SPD(170), RSHOCK, ACC(90) } },
    { 8, 601,  9, 602, KIND_JEWEL,   0, 48000, "Phylactery",            { HREG(180), MREG(180), CON(100) } },

    { 9, 212, 11, 212, KIND_WEAPON, 76, 54000, "Dawnbreaker",           { FIRE, STR(200), ACC(150) } },
    { 9, 233, 11, 233, KIND_WEAPON, 74, 54000, "Staff of the Abyss",    { MAG(240), MREG(200), ACID } },
    { 9, 701, 13, 701, KIND_ARMOR,  70, 52000, "Shroud of Whispers",    { MAG(200), STL(200), MREG(150) } },
    { 9, 416, 11, 416, KIND_JEWEL,   0, 54000, "Aegis Loop",            { SHIELD(80), CON(200), RFIRE } },

    {10, 217, 11, 217, KIND_WEAPON, 88, 65000, "Torment's End",         { PIERCE, STR(250), SPD(150) } },
    {10, 227, 11, 227, KIND_WEAPON, 82, 65000, "Last Breath",           { POISON, ACC(250), SPD(200) } },
    {10, 709,  4, 709, KIND_ARMOR, 100, 64000, "Plate of the Undying", { CON(250), HREG(200), STR(150) } },
    {10, 600, 11, 602, KIND_JEWEL,   0, 65000, "The Amulet",            { STR(150), MAG(150), SPD(150) } },
} ;

#define NUM_ITEMS ((T_word16)(sizeof(G_items) / sizeof(G_items[0])))

#define ITEM_TYPE(p) ((T_word16)((p)->base + ((T_word16)(p)->colour << 12)))

static const T_lootItem *IFind(T_word16 objectType)
{
    T_word16 i ;

    /* All of them have a colour. */
    if ((objectType >> 12) == 0)
        return NULL ;
    for (i=0; i<NUM_ITEMS; i++)
        if (ITEM_TYPE(G_items + i) == objectType)
            return G_items + i ;
    return NULL ;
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
    memset(p_desc->effectTriggerOn, 0, sizeof(p_desc->effectTriggerOn)) ;
    memset(p_desc->effectType, 0, sizeof(p_desc->effectType)) ;
    memset(p_desc->effectData, 0, sizeof(p_desc->effectData)) ;
    p_desc->unique = 0 ;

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
        shown /= 10 ;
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
        return ITEM_TYPE(G_items) ;
    chosen = (T_word16)(RandomValue() % count) ;
    for (i=0; i<NUM_ITEMS; i++)
        if ((G_items[i].tier == wanted) && (chosen-- == 0))
            break ;
    return ITEM_TYPE(G_items + i) ;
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
    chance = (T_word16)(15 + 3 * tier) ;        /* in a thousand */
    if (hitPoints >= BIG_MONSTER)
        chance *= 3 ;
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
    wanted = (T_word16)(1 + tier / 4) ;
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

T_void LootStockStore(T_void)
{
    T_word16 tier = ITier() ;
    T_word16 i ;

    /* The shop is a level behind: the newest are only found. */
    if (tier < 2)
        return ;
    for (i=0; i<STORE_OFFERS; i++)
        StoreAddItem(IPick((T_word16)(tier - 1)), 1) ;
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  LOOT.C
 *-------------------------------------------------------------------------*/
