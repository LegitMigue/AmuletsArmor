/*-------------------------------------------------------------------------*
 * File:  DIFFIC.C
 *-------------------------------------------------------------------------*/
/**
 * Optional difficulty levels.  Everything here is a percentage of what the
 * original game does, so Normal changes nothing.  To rebalance, change the
 * table (see plan/JUGABILIDAD.md).
 *
 * @addtogroup DIFFIC
 * @brief Difficulty levels
 * @{
 *
 *<!-----------------------------------------------------------------------*/
#include <stdio.h>
#include <string.h>
#include "DIFFIC.H"
#include "STATS.H"

/* StatsChangePlayerHealth takes the damage as a signed 16 bit number. */
#define MAX_DAMAGE_TAKEN 32767

typedef struct {
    const char *name ;
    const char *description ;
    T_word16 damageTaken ;      /* % of the damage the player takes */
    T_word16 toughness ;        /* % of a monster's health */
    T_word16 monsters ;         /* % of the number of monsters */
    T_word16 speed ;            /* % of how fast monsters act */
    T_word16 experience ;       /* % of the experience of each blow */
    T_word16 questGold ;        /* % of the gold paid for a quest */
} T_difficultyLevel ;

static const T_difficultyLevel G_levels[DIFFICULTY_COUNT] = {
/*                                        taken tough  many speed    XP  gold */
    { "NORMAL", "The original game.",
                                           100,   100, 100,  100,  100,  100 },
    { "HARD", "Damage x1.35, health x1.3. XP x1.5, gold x1.25.",
                                           135,   130, 100,  100,  150,  125 },
    { "EXPERT", "Damage x1.75, health x1.7, monsters x1.25. XP x2.",
                                           175,   170, 125,  100,  200,  150 },
    { "BRUTAL", "Damage x2.5, health x2, monsters x1.5. XP x3.",
                                           250,   200, 150,  105,  300,  200 },
    { "TORMENT I", "Damage x3, health x3, monsters x2. XP x4.",
                                           300,   300, 200,  110,  400,  250 },
    { "TORMENT II", "Damage x3.6, health x4.5, monsters x2. XP x5.",
                                           360,   450, 200,  113,  500,  300 },
    { "TORMENT III", "Damage x4.3, health x6.5, monsters x2.5. XP x6.5.",
                                           430,   650, 250,  116,  650,  350 },
    { "TORMENT IV", "Damage x5.2, health x9, monsters x2.5. XP x8.",
                                           520,   900, 250,  120,  800,  400 },
    { "TORMENT V", "Damage x6.2, health x13, monsters x3. XP x10.",
                                           620,  1300, 300,  123, 1000,  450 },
    { "TORMENT VI", "Damage x7.5, health x18, monsters x3. XP x13.",
                                           750,  1800, 300,  126, 1300,  500 },
    { "TORMENT VII", "Damage x9, health x25, monsters x3.5. XP x16.",
                                           900,  2500, 350,  130, 1600,  550 },
    { "TORMENT VIII", "Damage x11, health x35, monsters x3.5. XP x20.",
                                          1100,  3500, 350,  133, 2000,  600 },
    { "TORMENT IX", "Damage x13.5, health x50, monsters x4. XP x26.",
                                          1350,  5000, 400,  136, 2600,  650 },
    { "TORMENT X", "Damage x16, health x70, monsters x4. XP x32.",
                                          1600,  7000, 400,  140, 3200,  700 },
} ;

/* Falls, lava and the like grow no further than this. */
#define MAX_ENVIRONMENT_DAMAGE 250

static E_Boolean G_environment = FALSE ;

static T_word16 G_level = DIFFICULTY_NORMAL ;

/* the mission being played; see what a character has earned, below */
static T_void ILowerMission(T_word16 level) ;

static const T_difficultyLevel *ILevel(T_word16 level)
{
    return G_levels + ((level < DIFFICULTY_COUNT) ? level : DIFFICULTY_NORMAL) ;
}

T_void DifficultySet(T_word16 level)
{
    G_level = (level < DIFFICULTY_COUNT) ? level : DIFFICULTY_NORMAL ;
    ILowerMission(G_level) ;
}

E_difficulty DifficultyGet(T_void)
{
    return (E_difficulty)G_level ;
}

const char *DifficultyName(T_word16 level)
{
    return ILevel(level)->name ;
}

const char *DifficultyDescription(T_word16 level)
{
    return ILevel(level)->description ;
}

const char *DifficultySummary(T_word16 level)
{
    static char text[64] ;
    const T_difficultyLevel *p_level = ILevel(level) ;

    if ((level == DIFFICULTY_NORMAL) || (level >= DIFFICULTY_COUNT))
        return p_level->description ;
    sprintf(text, "Dmg x%g HP x%g Foes x%g XP x%g",
            p_level->damageTaken / 100.0, p_level->toughness / 100.0,
            p_level->monsters / 100.0, p_level->experience / 100.0) ;
    return text ;
}

T_void DifficultyEnvironment(E_Boolean isEnvironment)
{
    G_environment = isEnvironment ;
}

E_Boolean DifficultyIsEnvironment(T_void)
{
    return G_environment ;
}

T_word16 DifficultyDamageTaken(T_word16 amount)
{
    T_word32 scaled ;
    T_word32 percent = ILevel(G_level)->damageTaken ;

    if (G_level == DIFFICULTY_NORMAL)
        return amount ;
    if (G_environment && (percent > MAX_ENVIRONMENT_DAMAGE))
        percent = MAX_ENVIRONMENT_DAMAGE ;
    scaled = ((T_word32)amount * percent) / 100 ;
    if (scaled > MAX_DAMAGE_TAKEN)
        scaled = MAX_DAMAGE_TAKEN ;
    return (T_word16)scaled ;
}

T_word32 DifficultyDamageDealt(T_word32 amount)
{
    T_word32 toughness = ILevel(G_level)->toughness ;
    T_word32 scaled ;

    /* In two parts, so that no amount overflows. */
    scaled = (amount / toughness) * 100 +
             ((amount % toughness) * 100) / toughness ;
    /* A hit that did something still does. */
    if ((scaled == 0) && (amount != 0))
        scaled = 1 ;
    return scaled ;
}

T_word16 DifficultyCreatureRegen(T_word16 rate, T_word16 *p_carry)
{
    T_word32 toughness = ILevel(G_level)->toughness ;
    T_word32 total = (T_word32)rate * 100 + *p_carry ;

    /* Health is counted in the original's units, so what comes back on its
       own shrinks like the blows do. */
    *p_carry = (T_word16)(total % toughness) ;
    return (T_word16)(total / toughness) ;
}

T_word32 DifficultyCreatureUpdateTime(T_word32 time)
{
    return (time * 100) / ILevel(G_level)->speed ;
}

T_word16 DifficultyMonsters(T_void)
{
    return ILevel(G_level)->monsters ;
}

T_sword32 DifficultyExperience(T_sword32 amount)
{
    T_word32 percent = ILevel(G_level)->experience ;
    T_word32 whole, scaled ;

    if (amount <= 0)
        return amount ;
    whole = (T_word32)amount / 100 ;
    if (whole >= 0x7FFFFFFFUL / percent)
        return 0x7FFFFFFFL ;
    scaled = whole * percent + (((T_word32)amount % 100) * percent) / 100 ;
    return (T_sword32)scaled ;
}

T_word16 DifficultyGoldBonus(T_word16 reward)
{
    return (T_word16)(((T_word32)reward * (ILevel(G_level)->questGold - 100)) / 100) ;
}

/* ---- What a character has earned ---- */

#define PROGRESS_MAGIC      "AAP1"
#define MOST_BOUGHT         16
#define MOST_MISSIONS       16      /* left half done */

typedef struct {
    T_word16 classType ;
    T_word16 beaten ;           /* the highest level a mission was finished
                                   in, from Brutal on */
    T_word32 missions ;         /* finished */
    T_word16 numBought ;
    T_word16 bought[MOST_BOUGHT] ;
    T_word16 adventure[MOST_MISSIONS] ;     /* started, by its first map */
    T_word16 lowest[MOST_MISSIONS] ;        /* level used in it so far */
} T_progress ;

static T_progress G_progress ;

/* What the store offers, kept after the shop level in the file. */
#define MOST_OFFERS         12

typedef struct {
    T_word32 stocked ;          /* missions whose offers are in */
    T_word16 count ;
    T_word16 offer[MOST_OFFERS] ;   /* the oldest first */
} T_offers ;

static T_offers G_offers ;
static E_Boolean G_haveCharacter = FALSE ;
/* The level of the last mission finished, for what the store offers.  Kept
   after the rest in the file, where older files have nothing. */
static T_word16 G_shopLevel = 0 ;
static T_word16 G_adventure = 0 ;           /* being played, 0 for none */

static T_word16 IMissionSlot(T_word16 adventure)
{
    T_word16 i ;

    for (i=0; i<MOST_MISSIONS; i++)
        if (G_progress.adventure[i] == adventure)
            break ;
    return i ;
}

static T_void ILowerMission(T_word16 level)
{
    T_word16 slot ;

    if (G_adventure == 0)
        return ;
    slot = IMissionSlot(G_adventure) ;
    if ((slot < MOST_MISSIONS) && (level < G_progress.lowest[slot]))
        G_progress.lowest[slot] = level ;
}

T_void DifficultyMissionBegin(T_word16 adventure, E_Boolean fromStart)
{
    T_word16 slot ;

    G_adventure = adventure ;
    if (adventure == 0)
        return ;
    slot = IMissionSlot(adventure) ;
    if (slot >= MOST_MISSIONS) {
        slot = IMissionSlot(0) ;
        if (slot >= MOST_MISSIONS)
            slot = 0 ;
        G_progress.adventure[slot] = adventure ;
        fromStart = TRUE ;
    }
    if (fromStart || (G_level < G_progress.lowest[slot]))
        G_progress.lowest[slot] = G_level ;
}

T_void DifficultyMissionLeave(T_void)
{
    G_adventure = 0 ;
}

T_word16 DifficultyMissionLevel(T_void)
{
    T_word16 slot ;

    if (G_adventure != 0) {
        slot = IMissionSlot(G_adventure) ;
        if ((slot < MOST_MISSIONS) && (G_progress.lowest[slot] < G_level))
            return G_progress.lowest[slot] ;
    }
    return G_level ;
}

T_word16 DifficultyHighestOpen(T_void)
{
    if (!G_haveCharacter)
        return DIFFICULTY_COUNT - 1 ;
    if (G_progress.beaten < DIFFICULTY_BRUTAL)
        return DIFFICULTY_BRUTAL ;
    return (G_progress.beaten < DIFFICULTY_TORMENT_10) ?
            (T_word16)(G_progress.beaten + 1) :
            (T_word16)DIFFICULTY_TORMENT_10 ;
}

T_void DifficultyKeepOpen(T_void)
{
    if (G_level > DifficultyHighestOpen())
        G_level = DifficultyHighestOpen() ;
}

E_Boolean DifficultyMissionDone(T_void)
{
    T_word16 open = DifficultyHighestOpen() ;
    T_word16 level = DifficultyMissionLevel() ;
    T_word16 slot ;

    if (G_adventure != 0) {
        slot = IMissionSlot(G_adventure) ;
        if (slot < MOST_MISSIONS)
            G_progress.adventure[slot] = 0 ;
        G_adventure = 0 ;
    }
    if ((level >= DIFFICULTY_BRUTAL) && (level > G_progress.beaten))
        G_progress.beaten = level ;
    G_progress.missions++ ;
    G_progress.numBought = 0 ;
    G_shopLevel = level ;
    return (DifficultyHighestOpen() > open) ? TRUE : FALSE ;
}

T_word16 DifficultyShopLevel(T_void)
{
    return G_shopLevel ;
}

T_word32 DifficultyShopSeed(T_void)
{
    return DifficultyShopSeedFor(G_progress.missions) ;
}

T_word32 DifficultyShopSeedFor(T_word32 missions)
{
    const T_byte8 *p_name = StatsGetName() ;
    T_word32 seed = 2166136261UL ;
    T_word16 i ;

    for (i=0; (i<STATS_CHARACTER_NAME_MAX_LENGTH) && p_name[i]; i++)
        seed = (seed ^ p_name[i]) * 16777619UL ;
    seed = (seed ^ (T_word32)StatsGetPlayerClassType()) * 16777619UL ;
    seed = (seed ^ missions) * 16777619UL ;
    return seed ? seed : 1 ;
}

T_word32 DifficultyShopMissions(T_void)
{
    return G_progress.missions ;
}

T_word32 DifficultyShopStocked(T_void)
{
    return G_offers.stocked ;
}

T_void DifficultyShopSetStocked(T_word32 missions)
{
    G_offers.stocked = missions ;
}

T_word16 DifficultyShopOffer(T_word16 index)
{
    return (index < G_offers.count) ? G_offers.offer[index] : 0 ;
}

static T_void IForgetOffer(T_word16 index)
{
    G_offers.count-- ;
    memmove(G_offers.offer + index, G_offers.offer + index + 1,
            (G_offers.count - index) * sizeof(G_offers.offer[0])) ;
}

T_word16 DifficultyShopKeep(T_word16 objectType)
{
    T_word16 i, gone = 0 ;

    for (i=0; i<G_offers.count; i++)
        if (G_offers.offer[i] == objectType)
            return 0 ;
    if (G_offers.count == MOST_OFFERS) {
        gone = G_offers.offer[0] ;
        IForgetOffer(0) ;
    }
    G_offers.offer[G_offers.count++] = objectType ;
    return gone ;
}

T_void DifficultyShopBought(T_word16 objectType)
{
    T_word16 i ;

    for (i=0; i<G_offers.count; i++)
        if (G_offers.offer[i] == objectType) {
            IForgetOffer(i) ;
            break ;
        }
    if (!DifficultyShopWasBought(objectType) &&
            (G_progress.numBought < MOST_BOUGHT))
        G_progress.bought[G_progress.numBought++] = objectType ;
}

E_Boolean DifficultyShopWasBought(T_word16 objectType)
{
    T_word16 i ;

    for (i=0; i<G_progress.numBought; i++)
        if (G_progress.bought[i] == objectType)
            return TRUE ;
    return FALSE ;
}

T_void DifficultyProgressReset(T_void)
{
    memset(&G_progress, 0, sizeof(G_progress)) ;
    memset(&G_offers, 0, sizeof(G_offers)) ;
    G_haveCharacter = FALSE ;
    G_adventure = 0 ;
    G_shopLevel = 0 ;
}

static T_void IProgressName(char *p_name, size_t size, const T_byte8 *filename)
{
    snprintf(p_name, size, "%s.P", (const char *)filename) ;
}

T_void DifficultyProgressWrite(const T_byte8 *filename)
{
    char name[80] ;
    FILE *fp ;

    IProgressName(name, sizeof(name), filename) ;
    fp = fopen(name, "wb") ;
    if (fp == NULL)
        return ;
    /* a character just made is saved before it is ever loaded */
    G_haveCharacter = TRUE ;
    G_progress.classType = (T_word16)StatsGetPlayerClassType() ;
    fwrite(PROGRESS_MAGIC, 1, 4, fp) ;
    fwrite(&G_progress, sizeof(G_progress), 1, fp) ;
    fwrite(&G_shopLevel, sizeof(G_shopLevel), 1, fp) ;
    fwrite(&G_offers, sizeof(G_offers), 1, fp) ;
    fclose(fp) ;
}

/* Called with the character read, as the class and the quests count. */
T_void DifficultyProgressRead(const T_byte8 *filename)
{
    char name[80] ;
    char magic[4] ;
    T_progress progress ;
    FILE *fp ;

    DifficultyProgressReset() ;
    G_haveCharacter = TRUE ;
    IProgressName(name, sizeof(name), filename) ;
    fp = fopen(name, "rb") ;
    if (fp != NULL) {
        if ((fread(magic, 1, 4, fp) == 4) &&
                (memcmp(magic, PROGRESS_MAGIC, 4) == 0) &&
                (fread(&progress, sizeof(progress), 1, fp) == 1) &&
                (progress.classType == (T_word16)StatsGetPlayerClassType()) &&
                (progress.beaten < DIFFICULTY_COUNT) &&
                (progress.numBought <= MOST_BOUGHT)) {
            G_progress = progress ;
            if ((fread(&G_shopLevel, sizeof(G_shopLevel), 1, fp) != 1) ||
                    (G_shopLevel >= DIFFICULTY_COUNT))
                G_shopLevel = 0 ;
            if ((fread(&G_offers, sizeof(G_offers), 1, fp) != 1) ||
                    (G_offers.count > MOST_OFFERS)) {
                /* From before offers were kept: only what the last
                   mission brought can still be told. */
                memset(&G_offers, 0, sizeof(G_offers)) ;
                if (G_progress.missions != 0)
                    G_offers.stocked = G_progress.missions - 1 ;
            }
        }
        fclose(fp) ;
    }
    DifficultyKeepOpen() ;
}

T_void DifficultyProgressRemove(const T_byte8 *filename)
{
    char name[80] ;

    IProgressName(name, sizeof(name), filename) ;
    remove(name) ;
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  DIFFIC.C
 *-------------------------------------------------------------------------*/
