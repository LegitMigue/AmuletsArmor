/****************************************************************************/
/*    FILE:  SKILLS.H                                                       */
/****************************************************************************/
/* Passive skills bought with points, one for each level, in trees by family
   of classes.  They are kept in a file of their own beside each character
   (CHDATAnn.K). */
#ifndef _SKILLS_H_
#define _SKILLS_H_

#include "GENERAL.H"

#define SKILL_BRANCHES          3
#define SKILL_TIERS             5
#define SKILL_COLUMNS           3
#define SKILL_MAX_EFFECTS       3
#define SKILLS_MAX              48      /* in one tree */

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

/* The tree of the active character's class: one for each family. */
E_Boolean SkillsHaveTree(T_void) ;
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

/* What the skills give of an effect, in all. */
T_word32 SkillsValue(E_skillEffect effect) ;
/* A figure raised by that many hundredths. */
T_word32 SkillsRaised(T_word32 figure, E_skillEffect effect) ;

T_word32 SkillsDamageTaken(T_word32 damage, E_Boolean elemental) ;
T_word32 SkillsManaCost(T_word32 cost) ;
T_word32 SkillsDuration(T_word32 duration, T_word32 most) ;
T_word32 SkillsPrice(T_word32 price) ;
/* TRUE when this tick of hunger and thirst is spared. */
E_Boolean SkillsSpareRations(T_void) ;
T_void SkillsNewMission(T_void) ;
/* TRUE once a mission for a character that cannot be broken. */
E_Boolean SkillsSurviveDeath(T_void) ;

T_void SkillsReset(T_void) ;
T_void SkillsFileWrite(const T_byte8 *filename) ;
T_void SkillsFileRead(const T_byte8 *filename) ;
T_void SkillsFileRemove(const T_byte8 *filename) ;

#endif

/****************************************************************************/
/*    END OF FILE:  SKILLS.H                                                */
/****************************************************************************/
