/*-------------------------------------------------------------------------*
 * File:  SKILLS.C
 *-------------------------------------------------------------------------*/
/**
 * Passive skills bought with points, one for each level.
 *
 * @addtogroup SKILLS
 * @brief Skill trees
 * @{
 *
 *<!-----------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include "SKILLS.H"
#include "STATS.H"

/* A skill's place in its table is how it is saved: add only at the end. */
#include "SKILLDATA.H"

#define NUM_OF(table)       (sizeof(table)/sizeof((table)[0]))
#define FILE_MAGIC          "AAK1"
#define RESPEC_PRICE        100     /* for each point, in copper */
#define MOST_REDUCTION      75      /* % of a blow */

#define MOST_MANA_SAVED     50      /* % of a spell's cost */

typedef struct {
    const char *name ;
    const char **branches ;
    const T_skill *skills ;
    T_word16 count ;
} T_tree ;

typedef char skills_fit[((NUM_OF(G_warriorSkills) <= SKILLS_MAX) &&
        (NUM_OF(G_explorerSkills) <= SKILLS_MAX) &&
        (NUM_OF(G_mageSkills) <= SKILLS_MAX) &&
        (NUM_OF(G_sacredSkills) <= SKILLS_MAX)) ? 1 : -1] ;

#define TREE(name, family) \
    { name, G_##family##Branches, G_##family##Skills, \
      (T_word16)NUM_OF(G_##family##Skills) }

static const T_tree G_warriorTree = TREE("Warrior Skills", warrior) ;
static const T_tree G_explorerTree = TREE("Explorer Skills", explorer) ;
static const T_tree G_mageTree = TREE("Mage Skills", mage) ;
static const T_tree G_sacredTree = TREE("Sacred Skills", sacred) ;

static T_word16 G_ranks[SKILLS_MAX] ;
static E_Boolean G_survived = FALSE ;
static T_word32 G_rations = 0 ;

/* The tree of the active character's class, or none. */
static const T_tree *ITree(T_void)
{
    switch (StatsGetPlayerClassType()) {
        case CLASS_CITIZEN:
        case CLASS_KNIGHT:
        case CLASS_SAILOR:
        case CLASS_MERCENARY:
            return &G_warriorTree ;
        case CLASS_ROGUE:
        case CLASS_ARCHER:
            return &G_explorerTree ;
        case CLASS_MAGE:
        case CLASS_WARLOCK:
        case CLASS_MAGICIAN:
            return &G_mageTree ;
        case CLASS_PRIEST:
        case CLASS_PALADIN:
            return &G_sacredTree ;
        default:
            return NULL ;
    }
}

E_Boolean SkillsHaveTree(T_void)
{
    return ITree() ? TRUE : FALSE ;
}

const char *SkillsTreeName(T_void)
{
    return ITree() ? ITree()->name : "Skills" ;
}

const char *SkillsBranchName(T_word16 branch)
{
    return (ITree() && (branch < SKILL_BRANCHES)) ?
            ITree()->branches[branch] : "" ;
}

T_word16 SkillsCount(T_void)
{
    return ITree() ? ITree()->count : 0 ;
}

const T_skill *SkillsGet(T_word16 index)
{
    return (index < SkillsCount()) ? &ITree()->skills[index] : NULL ;
}

T_word16 SkillsRank(T_word16 index)
{
    return (index < SkillsCount()) ? G_ranks[index] : 0 ;
}

T_word32 SkillsPointsSpent(T_void)
{
    T_word32 spent = 0 ;
    T_word16 i ;

    for (i=0; i<SkillsCount(); i++)
        spent += G_ranks[i] ;
    return spent ;
}

T_word32 SkillsPointsFree(T_void)
{
    T_word32 have = StatsGetPlayerLevel() ;
    T_word32 spent = SkillsPointsSpent() ;

    return (have > spent) ? have - spent : 0 ;
}

T_word32 SkillsPointsInBranch(T_word16 branch)
{
    T_word32 spent = 0 ;
    T_word16 i ;

    for (i=0; i<SkillsCount(); i++)
        if (SkillsGet(i)->branch == branch)
            spent += G_ranks[i] ;
    return spent ;
}

T_word16 SkillsTierNeeds(T_word16 tier)
{
    static const T_word16 needs[SKILL_TIERS] = { 0, 5, 12, 20, 30 } ;

    return (tier < SKILL_TIERS) ? needs[tier] : 0 ;
}

E_Boolean SkillsCanRaise(T_word16 index)
{
    const T_skill *p_skill = SkillsGet(index) ;

    if ((p_skill == NULL) || (SkillsPointsFree() == 0))
        return FALSE ;
    if ((p_skill->maxRank != 0) && (G_ranks[index] >= p_skill->maxRank))
        return FALSE ;
    if (G_ranks[index] == 0xFFFF)
        return FALSE ;
    return (SkillsPointsInBranch(p_skill->branch) >=
            SkillsTierNeeds(p_skill->tier)) ? TRUE : FALSE ;
}

E_Boolean SkillsRaise(T_word16 index)
{
    if (!SkillsCanRaise(index))
        return FALSE ;
    G_ranks[index]++ ;
    StatsRecalculate() ;
    return TRUE ;
}

T_word32 SkillsRespecCost(T_void)
{
    return SkillsPointsSpent() * RESPEC_PRICE ;
}

E_Boolean SkillsRespec(T_void)
{
    T_word32 cost = SkillsRespecCost() ;

    if ((cost == 0) || ((T_word32)StatsGetPlayerTotalCarriedWealth() < cost))
        return FALSE ;
    StatsChangePlayerTotalCarriedWealth(-(T_sword32)cost) ;
    memset(G_ranks, 0, sizeof(G_ranks)) ;
    StatsRecalculate() ;
    return TRUE ;
}

T_word32 SkillsValue(E_skillEffect effect)
{
    T_word32 sum = 0 ;
    T_word16 i, j ;

    for (i=0; i<SkillsCount(); i++) {
        if (G_ranks[i] == 0)
            continue ;
        for (j=0; j<SKILL_MAX_EFFECTS; j++)
            if (SkillsGet(i)->effects[j].effect == effect)
                sum += (T_word32)G_ranks[i] *
                        SkillsGet(i)->effects[j].perRank ;
    }
    return sum ;
}

T_word32 SkillsRaised(T_word32 figure, E_skillEffect effect)
{
    unsigned long long more ;

    more = ((unsigned long long)figure * SkillsValue(effect)) / 100 ;
    more += figure ;
    return (more > 0x7FFFFFFFUL) ? 0x7FFFFFFFUL : (T_word32)more ;
}

T_word32 SkillsDamageTaken(T_word32 damage, E_Boolean elemental)
{
    T_word32 less = SkillsValue(SKILL_DAMAGE_REDUCTION) ;

    if (elemental)
        less += SkillsValue(SKILL_ELEMENT_REDUCTION) ;
    if (StatsGetPlayerHealth() < (StatsGetPlayerMaxHealth() * 3) / 10)
        less += SkillsValue(SKILL_WOUNDED_REDUCTION) ;
    if (less > MOST_REDUCTION)
        less = MOST_REDUCTION ;
    return damage - (damage * less) / 100 ;
}

T_word32 SkillsManaCost(T_word32 cost)
{
    T_word32 less = SkillsValue(SKILL_MANA_COST) ;

    if (less > MOST_MANA_SAVED)
        less = MOST_MANA_SAVED ;
    return cost - (cost * less) / 100 ;
}

/* A lasting spell made to last longer, within what an effect can. */
T_word32 SkillsDuration(T_word32 duration, T_word32 most)
{
    T_word32 longer = SkillsRaised(duration, SKILL_SPELL_DURATION) ;

    return (longer > most) ? ((duration > most) ? duration : most) : longer ;
}

T_word32 SkillsPrice(T_word32 price)
{
    T_word32 less = SkillsValue(SKILL_PRICES) ;

    if (less > 50)
        less = 50 ;
    return price - (T_word32)(((unsigned long long)price * less) / 100) ;
}

E_Boolean SkillsSpareRations(T_void)
{
    G_rations += SkillsValue(SKILL_RATIONS) ;
    if (G_rations < 100)
        return FALSE ;
    G_rations -= 100 ;
    return TRUE ;
}

T_void SkillsNewMission(T_void)
{
    G_survived = FALSE ;
}

E_Boolean SkillsSurviveDeath(T_void)
{
    if (G_survived || (SkillsValue(SKILL_UNBREAKABLE) == 0))
        return FALSE ;
    G_survived = TRUE ;
    return TRUE ;
}

T_void SkillsReset(T_void)
{
    memset(G_ranks, 0, sizeof(G_ranks)) ;
    G_survived = FALSE ;
    G_rations = 0 ;
}

static T_void IFileName(char *p_name, size_t size, const T_byte8 *filename)
{
    snprintf(p_name, size, "%s.K", (const char *)filename) ;
}

/* magic, class, number of ranks, ranks */
T_void SkillsFileWrite(const T_byte8 *filename)
{
    char name[80] ;
    FILE *fp ;
    T_word16 header[2] ;

    IFileName(name, sizeof(name), filename) ;
    if (SkillsPointsSpent() == 0) {
        remove(name) ;
        return ;
    }
    fp = fopen(name, "wb") ;
    if (fp == NULL)
        return ;
    header[0] = (T_word16)StatsGetPlayerClassType() ;
    header[1] = SkillsCount() ;
    fwrite(FILE_MAGIC, 1, 4, fp) ;
    fwrite(header, sizeof(header[0]), 2, fp) ;
    fwrite(G_ranks, sizeof(G_ranks[0]), header[1], fp) ;
    fclose(fp) ;
}

T_void SkillsFileRead(const T_byte8 *filename)
{
    char name[80] ;
    char magic[4] ;
    FILE *fp ;
    T_word16 header[2] ;
    T_word16 ranks[SKILLS_MAX] ;
    T_word16 i ;

    SkillsReset() ;
    IFileName(name, sizeof(name), filename) ;
    fp = fopen(name, "rb") ;
    if (fp == NULL)
        return ;
    if ((fread(magic, 1, 4, fp) == 4) && (memcmp(magic, FILE_MAGIC, 4) == 0) &&
            (fread(header, sizeof(header[0]), 2, fp) == 2) &&
            (header[0] == (T_word16)StatsGetPlayerClassType()) &&
            (header[1] <= SkillsCount()) &&
            (fread(ranks, sizeof(ranks[0]), header[1], fp) == header[1])) {
        for (i=0; i<header[1]; i++)
            if ((SkillsGet(i)->maxRank == 0) ||
                    (ranks[i] <= SkillsGet(i)->maxRank))
                G_ranks[i] = ranks[i] ;
        /* More points than the character has levels for: not its file. */
        if (SkillsPointsSpent() > StatsGetPlayerLevel())
            SkillsReset() ;
    }
    fclose(fp) ;
}

T_void SkillsFileRemove(const T_byte8 *filename)
{
    char name[80] ;

    IFileName(name, sizeof(name), filename) ;
    remove(name) ;
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  SKILLS.C
 *-------------------------------------------------------------------------*/
