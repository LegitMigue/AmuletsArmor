/****************************************************************************/
/*    FILE:  SKILLS.H                                                       */
/****************************************************************************/
/* Passive skills bought with points, one for each level, in trees by family
   of classes.  A character may buy in the other families' trees too, at twice
   the price and without their last row.  The Fortune tree, of experience,
   finds and trade, is everyone's.  The ranks are kept in a file of their own
   beside each character (CHDATAnn.K). */
#ifndef _SKILLS_H_
#define _SKILLS_H_

#include "GENERAL.H"
#include "SPELTYPE.H"

#define SKILL_BRANCHES          3
#define SKILL_TIERS             5
#define SKILL_COLUMNS           3
#define SKILL_MAX_EFFECTS       3
#define SKILLS_MAX              48      /* in one tree */
#define SKILL_TREES             5       /* one for each family, and one more */
#define SKILL_TREE_FORTUNE      4       /* everyone's own */
#define SKILL_FOREIGN_COST      2       /* points a rank in another's tree */

typedef enum {
    SKILL_EFFECT_NONE,
    SKILL_MELEE_DAMAGE,         /* % */
    SKILL_ATTACK_SPEED,         /* % */
    SKILL_CRITICAL_CHANCE,      /* points of % */
    SKILL_CRITICAL_DAMAGE,      /* % */
    SKILL_OPENING_DAMAGE,       /* %, on an unhurt creature */
    SKILL_FINISHING_DAMAGE,     /* %, on a creature nearly dead */
    SKILL_LIFE_ON_HIT,          /* thousandths of the most health */
    SKILL_LIFE_ON_CRITICAL,     /* thousandths of the most health */
    SKILL_LIFE_ON_KILL,         /* thousandths of the most health */
    SKILL_MAX_HEALTH,           /* % */
    SKILL_MAX_MANA,             /* % */
    SKILL_HEALTH_REGEN,         /* % */
    SKILL_MANA_REGEN,           /* % */
    SKILL_DAMAGE_REDUCTION,     /* % */
    SKILL_ELEMENT_REDUCTION,    /* %, fire, acid, electricity and poison */
    SKILL_WOUNDED_REDUCTION,    /* %, below 30 % of health */
    SKILL_ARMOR,                /* points */
    SKILL_DODGE,                /* points of % */
    SKILL_FALL,                 /* % faster a fall without harm */
    SKILL_UNBREAKABLE,          /* once a mission */
    SKILL_MAX_LOAD,             /* % */
    SKILL_MOVEMENT,             /* % */
    SKILL_JUMP,                 /* % */
    SKILL_EXPERIENCE,           /* % */
    SKILL_RATIONS,              /* % less food and water */
    SKILL_LOOT,                 /* % more chance of a Torment object */
    SKILL_PRICES,               /* % cheaper in the store */
    SKILL_BOLT_DAMAGE,          /* %, bolts and arrows */
    SKILL_SPELL_DAMAGE,         /* %, spells that hurt */
    SKILL_HEALING,              /* %, healing spells */
    SKILL_SPELL_POWER,          /* %, lasting spells with a figure */
    SKILL_SPELL_DURATION,       /* %, lasting spells */
    SKILL_SPELL_FOCUS,          /* points against a fizzle */
    SKILL_MANA_COST,            /* % less mana a spell */
    SKILL_MANA_ON_KILL,         /* thousandths of the most mana */
    SKILL_HIDE,                 /* points of % of going unnoticed */
    SKILL_LOCKPICK,             /* points of % with locks and pockets */
    /* The attributes counting for more, items and spells included */
    SKILL_STRENGTH,             /* % */
    SKILL_ACCURACY,             /* % */
    SKILL_SPEED,                /* % */
    SKILL_MAGIC,                /* % */
    /* One figure feeding another */
    SKILL_LEVEL_HEALTH,         /* points of health for each level */
    SKILL_LEVEL_MANA,           /* points of mana for each level */
    SKILL_CON_HEALTH,           /* % of health for each 100 constitution */
    SKILL_ARMOR_DAMAGE,         /* tenths of % of blows for each armor point */
    SKILL_MAGIC_DAMAGE,         /* % of blows for each 100 magic */
    SKILL_MAGIC_ARMOR,          /* armor for each 100 magic */
    SKILL_STEALTH_CRITICAL,     /* % critical damage for each 100 stealth */
    /* Damage that depends on how things stand */
    SKILL_RAGE,                 /* % of blows, in step with health missing */
    SKILL_HALE_DAMAGE,          /* %, above 90 % of health */
    SKILL_MANA_DAMAGE,          /* % of spells, in step with mana held */
    SKILL_TORMENT_DAMAGE,       /* %, for each Torment level */
    SKILL_RUSH_DAMAGE,          /* %, for a while after a kill */
    SKILL_BOLT_CRITICAL,        /* % of the blows' chance, for bolts */
    SKILL_SPELL_CRITICAL,       /* % that a spell hits twice as hard */
    /* The price of a keystone */
    SKILL_FRAGILE,              /* % more damage taken */
    SKILL_LESS_HEALTH,          /* % less most health */
    /* Odds and ends */
    SKILL_MANA_SHIELD,          /* % of damage paid with mana */
    SKILL_PAIN_MANA,            /* % of damage taken coming back as mana */
    SKILL_OVERHEAL,             /* % of healing past the most, as mana */
    SKILL_POTIONS,              /* % more from potions of health and mana */
    SKILL_SAVE_BOLT,            /* % that a bolt is not spent */
    SKILL_GOLD,                 /* % more gold from missions */
    /* Experience, finds and trade */
    SKILL_QUEST_EXPERIENCE,     /* % more experience for finishing a mission */
    SKILL_BIG_EXPERIENCE,       /* % more experience from strong monsters */
    SKILL_FINE_LOOT,            /* points of % that a find is of the level */
    SKILL_DOUBLE_LOOT,          /* % that a find brings a second one */
    SKILL_BIG_LOOT,             /* % more finds from strong monsters */
    SKILL_SELL,                 /* % more when selling in the store */
    SKILL_OFFERS,               /* % of one more offer after a mission */
    SKILL_EFFECT_UNKNOWN
} E_skillEffect ;

typedef struct {
    E_skillEffect effect ;
    T_word16 perRank ;
} T_skillEffect ;

typedef struct {
    const char *name ;
    const char *description ;
    T_byte8 branch ;            /* 0 .. SKILL_BRANCHES-1 */
    T_byte8 tier ;              /* 0 .. SKILL_TIERS-1 */
    T_byte8 column ;            /* 0 .. SKILL_COLUMNS-1 */
    T_word16 maxRank ;          /* 0 for no limit */
    T_skillEffect effects[SKILL_MAX_EFFECTS] ;
} T_skill ;

/* The tree on show, which the functions that take an index or a branch speak
   of: the class's own until another is turned to. */
E_Boolean SkillsHaveTree(T_void) ;
T_void SkillsShowOwnTree(T_void) ;
T_void SkillsShowNextTree(T_sword16 step) ;
E_Boolean SkillsTreeIsForeign(T_void) ;
/* TRUE for the tree that is everyone's. */
E_Boolean SkillsTreeIsShared(T_void) ;
/* Points a rank costs in the tree on show. */
T_word16 SkillsRankCost(T_void) ;
/* TRUE for a skill that only the tree's own family can have. */
E_Boolean SkillsReserved(T_word16 index) ;
const char *SkillsTreeName(T_void) ;
const char *SkillsBranchName(T_word16 branch) ;
T_word16 SkillsCount(T_void) ;
const T_skill *SkillsGet(T_word16 index) ;

T_word16 SkillsRank(T_word16 index) ;
T_word32 SkillsPointsFree(T_void) ;
T_word32 SkillsPointsSpent(T_void) ;
T_word32 SkillsPointsInBranch(T_word16 branch) ;
/* Points that must be in the branch before a tier opens. */
T_word16 SkillsTierNeeds(T_word16 tier) ;
E_Boolean SkillsCanRaise(T_word16 index) ;
E_Boolean SkillsRaise(T_word16 index) ;

/* Taking every point back costs money. */
T_word32 SkillsRespecCost(T_void) ;
E_Boolean SkillsRespec(T_void) ;

/* What the skills of all the trees give of an effect, within its limit. */
T_word32 SkillsValue(E_skillEffect effect) ;
/* A figure raised by that many hundredths. */
T_word32 SkillsRaised(T_word32 figure, E_skillEffect effect) ;

T_word32 SkillsDamageTaken(T_word32 damage, E_Boolean elemental) ;
/* The % more that damage does as things stand now. */
typedef enum {
    SKILL_ATTACK_BLOW,
    SKILL_ATTACK_BOLT,
    SKILL_ATTACK_SPELL
} E_skillAttack ;
T_word32 SkillsSituationDamage(E_skillAttack attack) ;
/* The player has killed a monster. */
T_void SkillsKill(T_void) ;
T_word32 SkillsManaCost(T_word32 cost) ;
T_word32 SkillsDuration(T_word32 duration, T_word32 most) ;
T_word32 SkillsPrice(T_word32 price) ;
/* TRUE when this tick of hunger and thirst is spared. */
E_Boolean SkillsSpareRations(T_void) ;
T_void SkillsNewMission(T_void) ;
/* TRUE once a mission for a character that cannot be broken. */
E_Boolean SkillsSurviveDeath(T_void) ;

/* Proficiencies: the right to use what the class cannot, bought once with
   points at the same price in every family.  A proficiency's place here is how
   it is saved: add only at the end. */
typedef enum {
    PROFICIENCY_DAGGERS,
    PROFICIENCY_SWORDS,
    PROFICIENCY_AXES,
    PROFICIENCY_MACES,
    PROFICIENCY_CROSSBOWS,
    PROFICIENCY_CHAIN,
    PROFICIENCY_PLATE,          /* chain as well */
    PROFICIENCY_MAGE_BOOK,
    PROFICIENCY_CLERIC_BOOK,
    PROFICIENCY_UNKNOWN
} E_proficiency ;

const char *SkillsProficiencyName(E_proficiency which) ;
const char *SkillsProficiencyDescription(E_proficiency which) ;
T_word16 SkillsProficiencyCost(E_proficiency which) ;
/* TRUE when the class has it without buying it. */
E_Boolean SkillsProficiencyOfClass(E_proficiency which) ;
/* TRUE when points have given it. */
E_Boolean SkillsProficiencyBought(E_proficiency which) ;
E_Boolean SkillsCanLearn(E_proficiency which) ;
E_Boolean SkillsLearn(E_proficiency which) ;

/* The spell books: the class's own, and those bought.  One is in use at a
   time (SPELLS.C changes it). */
E_spellsSpellSystemType SkillsOwnBook(T_void) ;
E_Boolean SkillsKnowsBook(E_spellsSpellSystemType book) ;
/* The known book that follows this one; this one when there is no other. */
E_spellsSpellSystemType SkillsNextBook(E_spellsSpellSystemType book) ;
const char *SkillsBookName(E_spellsSpellSystemType book) ;

T_void SkillsReset(T_void) ;
T_void SkillsFileWrite(const T_byte8 *filename) ;
T_void SkillsFileRead(const T_byte8 *filename) ;
T_void SkillsFileRemove(const T_byte8 *filename) ;

#endif

/****************************************************************************/
/*    END OF FILE:  SKILLS.H                                                */
/****************************************************************************/
