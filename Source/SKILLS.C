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
#include "DIFFIC.H"
#include "INVENTOR.H"
#include "SKILLS.H"
#include "SPELLS.H"
#include "STATS.H"
#include "SYNCTIME.H"

/* A skill's place in its table is how it is saved: add only at the end. */
#include "SKILLDATA.H"

#define NUM_OF(table)       (sizeof(table)/sizeof((table)[0]))
#define FILE_MAGIC          "AAK2"
#define OLD_FILE_MAGIC      "AAK1"  /* the class's own tree only */
#define NO_TREE             (-1)
#define RESPEC_PRICE        100     /* for each point, in copper */
#define MOST_REDUCTION      75      /* % of a blow */

#define MOST_MANA_SAVED     50      /* % of a spell's cost */
#define RUSH_TICKS          700     /* ten seconds */

typedef struct {
    const char *name ;
    const char **branches ;
    const T_skill *skills ;
    T_word16 count ;
} T_tree ;

typedef char skills_fit[((NUM_OF(G_warriorSkills) <= SKILLS_MAX) &&
        (NUM_OF(G_explorerSkills) <= SKILLS_MAX) &&
        (NUM_OF(G_mageSkills) <= SKILLS_MAX) &&
        (NUM_OF(G_sacredSkills) <= SKILLS_MAX) &&
        (NUM_OF(G_fortuneSkills) <= SKILLS_MAX)) ? 1 : -1] ;

#define TREE(name, family) \
    { name, G_##family##Branches, G_##family##Skills, \
      (T_word16)NUM_OF(G_##family##Skills) }

/* A tree's place here is how it is saved: add only at the end. */
static const T_tree G_trees[SKILL_TREES] = {
    TREE("Warrior Skills", warrior),
    TREE("Explorer Skills", explorer),
    TREE("Mage Skills", mage),
    TREE("Sacred Skills", sacred),
    TREE("Fortune Skills", fortune),
} ;

#define CLASS_BIT(name)     (1 << CLASS_##name)
#define ALL_CLASSES         ((1 << CLASS_UNKNOWN) - 1)

typedef struct {
    const char *name ;
    const char *description ;
    T_word16 cost ;
    T_word16 lacking ;          /* the classes that have to buy it */
} T_proficiency ;

/* Who lacks what is the original rule, as INVENTOR.C tests it. */
static const T_proficiency G_proficiencies[PROFICIENCY_UNKNOWN] = {
    { "Daggers", "Use daggers", 3, CLASS_BIT(PRIEST) },
    { "Swords", "Use short and long swords", 3,
            CLASS_BIT(MAGE) | CLASS_BIT(PRIEST) | CLASS_BIT(ROGUE) |
            CLASS_BIT(MAGICIAN) },
    { "Axes", "Use axes", 3,
            CLASS_BIT(MAGE) | CLASS_BIT(PRIEST) | CLASS_BIT(ROGUE) |
            CLASS_BIT(MAGICIAN) },
    { "Maces", "Use maces", 3,
            CLASS_BIT(MAGE) | CLASS_BIT(MERCENARY) | CLASS_BIT(MAGICIAN) },
    { "Crossbows", "Use crossbows and buy bolts", 3,
            CLASS_BIT(MAGE) | CLASS_BIT(WARLOCK) | CLASS_BIT(PRIEST) |
            CLASS_BIT(PALADIN) | CLASS_BIT(MAGICIAN) },
    { "Chain Armor", "Wear chain armor", 3,
            CLASS_BIT(MAGE) | CLASS_BIT(ROGUE) | CLASS_BIT(MAGICIAN) },
    { "Plate Armor", "Wear plate and chain armor", 5,
            CLASS_BIT(WARLOCK) | CLASS_BIT(PRIEST) | CLASS_BIT(ARCHER) |
            CLASS_BIT(SAILOR) | CLASS_BIT(MAGE) | CLASS_BIT(ROGUE) |
            CLASS_BIT(MAGICIAN) },
    { "Mage Book", "Cast mage spells, with mage runes", 10,
            ALL_CLASSES & ~(CLASS_BIT(MAGE) | CLASS_BIT(WARLOCK) |
                    CLASS_BIT(MAGICIAN)) },
    { "Cleric Book", "Cast cleric spells, with cleric runes", 10,
            ALL_CLASSES & ~(CLASS_BIT(PRIEST) | CLASS_BIT(PALADIN)) },
} ;

static T_word16 G_ranks[SKILL_TREES][SKILLS_MAX] ;
static T_word16 G_learned = 0 ;         /* a bit for each proficiency bought */
static T_sword16 G_shown = NO_TREE ;    /* none chosen: the class's own */
static E_Boolean G_survived = FALSE ;
static E_Boolean G_rushing = FALSE ;
static T_word32 G_rushStart = 0 ;
static T_word32 G_rations = 0 ;

/* The tree of the active character's family, or none. */
static T_sword16 IOwnTree(T_void)
{
    switch (StatsGetPlayerClassType()) {
        case CLASS_CITIZEN:
        case CLASS_KNIGHT:
        case CLASS_SAILOR:
        case CLASS_MERCENARY:
            return 0 ;
        case CLASS_ROGUE:
        case CLASS_ARCHER:
            return 1 ;
        case CLASS_MAGE:
        case CLASS_WARLOCK:
        case CLASS_MAGICIAN:
            return 2 ;
        case CLASS_PRIEST:
        case CLASS_PALADIN:
            return 3 ;
        default:
            return NO_TREE ;
    }
}

static T_sword16 IShown(T_void)
{
    T_sword16 own = IOwnTree() ;

    return ((own == NO_TREE) || (G_shown == NO_TREE)) ? own : G_shown ;
}

static const T_tree *ITree(T_void)
{
    return (IShown() == NO_TREE) ? NULL : &G_trees[IShown()] ;
}

static E_Boolean IForeign(T_sword16 tree)
{
    return ((tree != IOwnTree()) && (tree != SKILL_TREE_FORTUNE)) ?
            TRUE : FALSE ;
}

static T_word16 ICost(T_sword16 tree)
{
    return IForeign(tree) ? SKILL_FOREIGN_COST : 1 ;
}

T_void SkillsShowOwnTree(T_void)
{
    G_shown = NO_TREE ;
}

T_void SkillsShowNextTree(T_sword16 step)
{
    if (IShown() != NO_TREE)
        G_shown = (T_sword16)((IShown() + SKILL_TREES + step) % SKILL_TREES) ;
}

E_Boolean SkillsTreeIsForeign(T_void)
{
    return IForeign(IShown()) ;
}

E_Boolean SkillsTreeIsShared(T_void)
{
    return (IShown() == SKILL_TREE_FORTUNE) ? TRUE : FALSE ;
}

T_word16 SkillsRankCost(T_void)
{
    return ICost(IShown()) ;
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

E_Boolean SkillsReserved(T_word16 index)
{
    const T_skill *p_skill = SkillsGet(index) ;

    return (p_skill && SkillsTreeIsForeign() &&
            (p_skill->tier == SKILL_TIERS - 1)) ? TRUE : FALSE ;
}

T_word16 SkillsRank(T_word16 index)
{
    return (index < SkillsCount()) ? G_ranks[IShown()][index] : 0 ;
}

T_word32 SkillsPointsSpent(T_void)
{
    T_word32 spent = 0 ;
    T_sword16 tree ;
    T_word16 i ;

    if (IOwnTree() == NO_TREE)
        return 0 ;
    for (tree=0; tree<SKILL_TREES; tree++)
        for (i=0; i<G_trees[tree].count; i++)
            spent += (T_word32)G_ranks[tree][i] * ICost(tree) ;
    for (i=0; i<PROFICIENCY_UNKNOWN; i++)
        if (G_learned & (1 << i))
            spent += G_proficiencies[i].cost ;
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
            spent += SkillsRank(i) ;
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

    if ((p_skill == NULL) || SkillsReserved(index) ||
            (SkillsPointsFree() < SkillsRankCost()))
        return FALSE ;
    if ((p_skill->maxRank != 0) && (SkillsRank(index) >= p_skill->maxRank))
        return FALSE ;
    if (SkillsRank(index) == 0xFFFF)
        return FALSE ;
    return (SkillsPointsInBranch(p_skill->branch) >=
            SkillsTierNeeds(p_skill->tier)) ? TRUE : FALSE ;
}

E_Boolean SkillsRaise(T_word16 index)
{
    if (!SkillsCanRaise(index))
        return FALSE ;
    G_ranks[IShown()][index]++ ;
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
    G_learned = 0 ;
    InventoryPutAwayUnusable() ;
    SpellsCheckBook() ;
    StatsRecalculate() ;
    return TRUE ;
}

const char *SkillsProficiencyName(E_proficiency which)
{
    return (which < PROFICIENCY_UNKNOWN) ? G_proficiencies[which].name : "" ;
}

const char *SkillsProficiencyDescription(E_proficiency which)
{
    return (which < PROFICIENCY_UNKNOWN) ?
            G_proficiencies[which].description : "" ;
}

T_word16 SkillsProficiencyCost(E_proficiency which)
{
    return (which < PROFICIENCY_UNKNOWN) ? G_proficiencies[which].cost : 0 ;
}

E_Boolean SkillsProficiencyOfClass(E_proficiency which)
{
    if ((which >= PROFICIENCY_UNKNOWN) || (IOwnTree() == NO_TREE))
        return FALSE ;
    return (G_proficiencies[which].lacking &
            (1 << StatsGetPlayerClassType())) ? FALSE : TRUE ;
}

E_Boolean SkillsProficiencyBought(E_proficiency which)
{
    T_word16 mask ;

    if (which >= PROFICIENCY_UNKNOWN)
        return FALSE ;
    mask = (T_word16)(1 << which) ;
    /* Whoever can wear plate can wear chain. */
    if (which == PROFICIENCY_CHAIN)
        mask |= (1 << PROFICIENCY_PLATE) ;
    return (G_learned & mask) ? TRUE : FALSE ;
}

E_Boolean SkillsCanLearn(E_proficiency which)
{
    if ((which >= PROFICIENCY_UNKNOWN) || (IOwnTree() == NO_TREE) ||
            SkillsProficiencyOfClass(which) || SkillsProficiencyBought(which))
        return FALSE ;
    return (SkillsPointsFree() >= SkillsProficiencyCost(which)) ?
            TRUE : FALSE ;
}

E_Boolean SkillsLearn(E_proficiency which)
{
    if (!SkillsCanLearn(which))
        return FALSE ;
    G_learned |= (T_word16)(1 << which) ;
    if (which == PROFICIENCY_MAGE_BOOK)
        SpellsAddBookPages(SPELL_SYSTEM_MAGE) ;
    if (which == PROFICIENCY_CLERIC_BOOK)
        SpellsAddBookPages(SPELL_SYSTEM_CLERIC) ;
    /* Plate gives chain too: what chain cost comes back. */
    if (which == PROFICIENCY_PLATE)
        G_learned &= (T_word16)~(1 << PROFICIENCY_CHAIN) ;
    StatsRecalculate() ;
    return TRUE ;
}

E_spellsSpellSystemType SkillsOwnBook(T_void)
{
    switch (StatsGetPlayerClassType()) {
        case CLASS_MAGE:
        case CLASS_WARLOCK:
        case CLASS_MAGICIAN:
            return SPELL_SYSTEM_MAGE ;
        case CLASS_PRIEST:
        case CLASS_PALADIN:
            return SPELL_SYSTEM_CLERIC ;
        default:
            return SPELL_SYSTEM_ARCANE ;
    }
}

E_Boolean SkillsKnowsBook(E_spellsSpellSystemType book)
{
    if (book == SkillsOwnBook())
        return TRUE ;
    if (book == SPELL_SYSTEM_MAGE)
        return SkillsProficiencyBought(PROFICIENCY_MAGE_BOOK) ;
    if (book == SPELL_SYSTEM_CLERIC)
        return SkillsProficiencyBought(PROFICIENCY_CLERIC_BOOK) ;
    return FALSE ;
}

E_spellsSpellSystemType SkillsNextBook(E_spellsSpellSystemType book)
{
    static const E_spellsSpellSystemType order[] = {
        SPELL_SYSTEM_ARCANE, SPELL_SYSTEM_MAGE, SPELL_SYSTEM_CLERIC
    } ;
    T_word16 at, step ;

    for (at=0; at<NUM_OF(order) - 1; at++)
        if (order[at] == book)
            break ;
    for (step=1; step<=NUM_OF(order); step++)
        if (SkillsKnowsBook(order[(at + step) % NUM_OF(order)]))
            return order[(at + step) % NUM_OF(order)] ;
    return book ;
}

const char *SkillsBookName(E_spellsSpellSystemType book)
{
    switch (book) {
        case SPELL_SYSTEM_MAGE:     return "Mage" ;
        case SPELL_SYSTEM_CLERIC:   return "Cleric" ;
        default:                    return "Arcane" ;
    }
}

/* The most an effect counts for, 0 for no limit.  One tree alone stays
   under these; several together could pass them. */
static T_word32 IMost(E_skillEffect effect)
{
    switch (effect) {
        case SKILL_MOVEMENT:        return 35 ; /* faster passes through */
        case SKILL_ATTACK_SPEED:    return 40 ;
        case SKILL_CRITICAL_CHANCE: return 25 ;
        case SKILL_DODGE:           return 30 ;
        case SKILL_JUMP:            return 40 ;
        case SKILL_FALL:            return 100 ;
        case SKILL_RATIONS:         return 75 ;
        case SKILL_EXPERIENCE:      return 150 ;
        case SKILL_FINE_LOOT:       return 50 ; /* every find, at that */
        case SKILL_DOUBLE_LOOT:     return 50 ;
        /* with the 50 off a price, selling never pays more than buying */
        case SKILL_SELL:            return 50 ;
        case SKILL_OFFERS:          return 100 ;
        case SKILL_LIFE_ON_HIT:     return 40 ;
        case SKILL_MANA_SHIELD:     return 50 ;
        case SKILL_SAVE_BOLT:       return 75 ;
        default:                    return 0 ;
    }
}

T_word32 SkillsValue(E_skillEffect effect)
{
    T_word32 sum = 0 ;
    T_sword16 tree ;
    T_word16 i, j ;
    const T_skill *p_skill ;

    if (IOwnTree() == NO_TREE)
        return 0 ;
    /* what is worn counts like ranks bought, up to the same limit */
    sum = InventoryEquippedSpecial((T_word16)(100 + effect)) ;
    for (tree=0; tree<SKILL_TREES; tree++)
        for (i=0; i<G_trees[tree].count; i++) {
            if (G_ranks[tree][i] == 0)
                continue ;
            p_skill = &G_trees[tree].skills[i] ;
            for (j=0; j<SKILL_MAX_EFFECTS; j++)
                if (p_skill->effects[j].effect == effect)
                    sum += (T_word32)G_ranks[tree][i] *
                            p_skill->effects[j].perRank ;
        }
    if (IMost(effect) && (sum > IMost(effect)))
        sum = IMost(effect) ;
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
    damage -= (damage * less) / 100 ;
    return damage + (damage * SkillsValue(SKILL_FRAGILE)) / 100 ;
}

T_void SkillsKill(T_void)
{
    G_rushing = TRUE ;
    G_rushStart = SyncTimeGet() ;
}

T_word32 SkillsSituationDamage(E_skillAttack attack)
{
    T_sword32 health = StatsGetPlayerHealth() ;
    T_sword32 most = StatsGetPlayerMaxHealth() ;
    T_word32 more = 0 ;
    T_word16 difficulty = (T_word16)DifficultyGet() ;

    if (health < 0)
        health = 0 ;
    if (difficulty >= DIFFICULTY_TORMENT_1)
        more += SkillsValue(SKILL_TORMENT_DAMAGE) *
                (difficulty - DIFFICULTY_TORMENT_1 + 1) ;
    if (G_rushing && (SyncTimeGet() - G_rushStart < RUSH_TICKS))
        more += SkillsValue(SKILL_RUSH_DAMAGE) ;
    if ((most > 0) && (health >= (most * 9) / 10))
        more += SkillsValue(SKILL_HALE_DAMAGE) ;
    if (attack == SKILL_ATTACK_BLOW) {
        if ((most > 0) && (health < most))
            more += (T_word32)(((unsigned long long)(most - health) *
                    SkillsValue(SKILL_RAGE)) / most) ;
        more += ((T_word32)StatsGetPlayerArmorValue() *
                SkillsValue(SKILL_ARMOR_DAMAGE)) / 10 ;
        more += ((T_word32)StatsGetPlayerAttribute(ATTRIBUTE_MAGIC) *
                SkillsValue(SKILL_MAGIC_DAMAGE)) / 100 ;
    } else if (attack == SKILL_ATTACK_SPELL) {
        T_sword32 mana = StatsGetPlayerMana() ;
        T_sword32 full = StatsGetPlayerMaxMana() ;

        if ((full > 0) && (mana > 0))
            more += (T_word32)(((unsigned long long)mana *
                    SkillsValue(SKILL_MANA_DAMAGE)) / full) ;
    }
    return more ;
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
    G_rushing = FALSE ;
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
    G_learned = 0 ;
    G_shown = NO_TREE ;
    G_survived = FALSE ;
    G_rushing = FALSE ;
    G_rations = 0 ;
}

static T_void IFileName(char *p_name, size_t size, const T_byte8 *filename)
{
    snprintf(p_name, size, "%s.K", (const char *)filename) ;
}

/* magic, class, number of trees, for each its number of ranks and ranks, and
   the proficiencies.  Files from before the proficiencies end without them;
   the oldest held the class's own tree only, with no number of trees. */
T_void SkillsFileWrite(const T_byte8 *filename)
{
    char name[80] ;
    FILE *fp ;
    T_word16 header[2] ;
    T_word16 tree ;

    IFileName(name, sizeof(name), filename) ;
    if (SkillsPointsSpent() == 0) {
        remove(name) ;
        return ;
    }
    fp = fopen(name, "wb") ;
    if (fp == NULL)
        return ;
    header[0] = (T_word16)StatsGetPlayerClassType() ;
    header[1] = SKILL_TREES ;
    fwrite(FILE_MAGIC, 1, 4, fp) ;
    fwrite(header, sizeof(header[0]), 2, fp) ;
    for (tree=0; tree<SKILL_TREES; tree++) {
        fwrite(&G_trees[tree].count, sizeof(T_word16), 1, fp) ;
        fwrite(G_ranks[tree], sizeof(T_word16), G_trees[tree].count, fp) ;
    }
    fwrite(&G_learned, sizeof(G_learned), 1, fp) ;
    fclose(fp) ;
}

/* The proficiencies at the end of a file, those the class has no need of
   left out. */
static T_void IReadProficiencies(FILE *fp)
{
    T_word16 mask ;
    T_word16 i ;

    if (fread(&mask, sizeof(mask), 1, fp) != 1)
        return ;
    for (i=0; i<PROFICIENCY_UNKNOWN; i++)
        if ((mask & (1 << i)) && !SkillsProficiencyOfClass((E_proficiency)i))
            G_learned |= (T_word16)(1 << i) ;
}

/* Reads a number of ranks of a tree, keeping those the tree can hold. */
static E_Boolean IReadRanks(FILE *fp, T_sword16 tree, T_word16 count)
{
    T_word16 ranks[SKILLS_MAX] ;
    const T_skill *p_skill ;
    T_word16 i ;

    if ((count > G_trees[tree].count) ||
            (fread(ranks, sizeof(ranks[0]), count, fp) != count))
        return FALSE ;
    for (i=0; i<count; i++) {
        p_skill = &G_trees[tree].skills[i] ;
        if ((p_skill->maxRank != 0) && (ranks[i] > p_skill->maxRank))
            continue ;
        if (IForeign(tree) && (p_skill->tier == SKILL_TIERS - 1))
            continue ;
        G_ranks[tree][i] = ranks[i] ;
    }
    return TRUE ;
}

T_void SkillsFileRead(const T_byte8 *filename)
{
    char name[80] ;
    char magic[4] ;
    FILE *fp ;
    T_word16 header[2] ;
    T_word16 count ;
    T_sword16 tree ;
    E_Boolean good = FALSE ;

    SkillsReset() ;
    if (IOwnTree() == NO_TREE)
        return ;
    IFileName(name, sizeof(name), filename) ;
    fp = fopen(name, "rb") ;
    if (fp == NULL)
        return ;
    if ((fread(magic, 1, 4, fp) == 4) &&
            (fread(header, sizeof(header[0]), 2, fp) == 2) &&
            (header[0] == (T_word16)StatsGetPlayerClassType())) {
        if (memcmp(magic, OLD_FILE_MAGIC, 4) == 0) {
            good = IReadRanks(fp, IOwnTree(), header[1]) ;
        } else if ((memcmp(magic, FILE_MAGIC, 4) == 0) &&
                (header[1] <= SKILL_TREES)) {
            good = TRUE ;
            for (tree=0; good && (tree<header[1]); tree++)
                good = ((fread(&count, sizeof(count), 1, fp) == 1) &&
                        IReadRanks(fp, tree, count)) ? TRUE : FALSE ;
            if (good)
                IReadProficiencies(fp) ;
        }
    }
    fclose(fp) ;
    /* A broken file, or more points than the character has levels for. */
    if (!good || (SkillsPointsSpent() > StatsGetPlayerLevel()))
        SkillsReset() ;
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
