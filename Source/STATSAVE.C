/*-------------------------------------------------------------------------*
 * File:  STATSAVE.C
 *-------------------------------------------------------------------------*/
/**
 * Level, attributes, experience, health and mana are wider than they were in
 * 1997.  Character files keep the old layout, so the characters made before
 * still load, and a second file beside each one holds the real values.
 *
 * @addtogroup STATSAVE
 * @brief Character statistics on disk
 * @{
 *
 *<!-----------------------------------------------------------------------*/
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "STATSAVE.H"

/* The original's limits, kept to in the old layout. */
#define OLD_MAX_LEVEL       255
#define OLD_MAX_ATTRIBUTE   100
#define OLD_MAX_HEALTH      30000
#define OLD_MAX_REGEN       28000
#define OLD_MAX_DAMAGE      0xFFFF
/* Short of 32 bits, so that the original can still add to it. */
#define OLD_MAX_EXPERIENCE  0xF0000000UL
#define OLD_MAX_NEEDED      0xFFFFFFFFUL

#define EXTRA_MAGIC         "AAX1"

/* T_playerStats as it was written in 1997. */
typedef struct {
    T_byte8             Name[STATS_CHARACTER_NAME_MAX_LENGTH];
    T_byte8             ClassName[30];
    T_byte8             ClassTitle[35];

    T_sword32           Health;
    T_sword32           MaxHealth;
    T_sword32           Mana;
    T_sword32           MaxMana;

    T_sword16           Food;
    T_sword16           MaxFood;
    T_sword16           Water;
    T_sword16           MaxWater;

    T_sword16           PoisonLevel;
    T_sword16           RegenHealth;
    T_sword16           RegenMana;

    T_word16            JumpPower;
    T_word16            JumpPowerMod;
    T_word16            Tallness;
    T_word16            ClimbHeight;
    T_word16            MaxVRunning;
    T_word16            MaxVWalking;

    T_word16            HeartRate;
    T_word16            MaxFallV;

    T_byte8             WeaponBaseDamage;
    T_sbyte8            WeaponBaseSpeed;
    T_word32            AttackSpeed;
    T_word16            AttackDamage;

    E_Boolean           playerisalive;

    T_byte8             ClassType;
    T_byte8             Attributes[NUM_ATTRIBUTES];
    T_sword16           AttributeMods[NUM_ATTRIBUTES];
    T_sword16           Coins[EQUIP_TOTAL_COIN_TYPES];
    T_sword16           Bolts[EQUIP_TOTAL_BOLT_TYPES];
    T_sword16           SavedCoins[EQUIP_TOTAL_COIN_TYPES];
    T_byte8             ArmorValues[EQUIP_NUMBER_OF_LOCATIONS];
    T_byte8             ArmorLevel;
    T_word16            Load;
    T_word16            MaxLoad;

    T_byte8             Level;
    T_word32            Experience;
    T_word32            ExpNeeded;

    T_byte8             SpellSystem;
    T_byte8             ActiveRunes[9];

    E_Boolean           HouseOwned[NUM_HOUSES];
    T_byte8             HasNotes[(MAX_NOTES/8)+1];
    T_word16            NumNotes;

    T_byte8             Notes[MAX_NOTE_SIZE];
    T_byte8             Identified[8193];
    T_byte8             password[MAX_SIZE_PASSWORD];

    T_byte8             CompletedAdventure;
    T_word16            CompletedMap;
    T_word16            CurrentQuestNumber;

    T_pastPlaces        pastPlaces ;
} T_oldStats ;

/* What the second file holds. */
typedef struct {
    char            magic[4] ;
    T_oldStats      old ;       /* the block these values belong to */
    T_word16        level ;
    T_word16        attributes[NUM_ATTRIBUTES] ;
    T_experience    experience ;
    T_experience    needed ;
    T_sword32       health, maxHealth, mana, maxMana ;
    T_sword32       regenHealth, regenMana ;
    T_word32        attackDamage ;
} T_extraStats ;

/* The stretches of the two layouts that are the same, from one member up to
   (not including) another.  Both must be as long in each, or this does not
   compile. */
#define LENGTH(type, from, to) (offsetof(type, to) - offsetof(type, from))
#define SAME(from, to) \
    typedef char same_##from[(LENGTH(T_playerStats, from, to) == \
            LENGTH(T_oldStats, from, to)) ? 1 : -1]
#define COPY(p_to, p_from, to_type, from, to) \
    memcpy(&(p_to)->from, &(p_from)->from, LENGTH(to_type, from, to))
#define REST(type, from) (sizeof(type) - offsetof(type, from))

SAME(Name, RegenHealth) ;
SAME(JumpPower, AttackDamage) ;
SAME(playerisalive, Attributes) ;
SAME(AttributeMods, Level) ;
typedef char same_rest[(REST(T_playerStats, SpellSystem) ==
        REST(T_oldStats, SpellSystem)) ? 1 : -1] ;
/* The size of the block in the files of the original. */
typedef char same_size[(sizeof(T_oldStats) == 9801) ? 1 : -1] ;

#define COPY_SAME(p_to, p_from, type) do { \
        COPY(p_to, p_from, type, Name, RegenHealth) ; \
        COPY(p_to, p_from, type, JumpPower, AttackDamage) ; \
        COPY(p_to, p_from, type, playerisalive, Attributes) ; \
        COPY(p_to, p_from, type, AttributeMods, Level) ; \
        memcpy(&(p_to)->SpellSystem, &(p_from)->SpellSystem, \
                REST(type, SpellSystem)) ; \
    } while (0)

static T_sword32 IAtMost(T_sword32 value, T_sword32 limit)
{
    return (value > limit) ? limit : value ;
}

static T_void IToOld(T_oldStats *p_old, const T_playerStats *p_stats)
{
    int i ;

    memset(p_old, 0, sizeof(*p_old)) ;
    COPY_SAME(p_old, p_stats, T_oldStats) ;

    p_old->MaxHealth = IAtMost(p_stats->MaxHealth, OLD_MAX_HEALTH) ;
    p_old->Health = IAtMost(p_stats->Health, p_old->MaxHealth) ;
    p_old->MaxMana = IAtMost(p_stats->MaxMana, OLD_MAX_HEALTH) ;
    p_old->Mana = IAtMost(p_stats->Mana, p_old->MaxMana) ;
    p_old->RegenHealth = (T_sword16)IAtMost(p_stats->RegenHealth, OLD_MAX_REGEN) ;
    p_old->RegenMana = (T_sword16)IAtMost(p_stats->RegenMana, OLD_MAX_REGEN) ;
    p_old->AttackDamage = (T_word16)((p_stats->AttackDamage > OLD_MAX_DAMAGE) ?
            OLD_MAX_DAMAGE : p_stats->AttackDamage) ;
    for (i=0; i<NUM_ATTRIBUTES; i++)
        p_old->Attributes[i] =
                (T_byte8)IAtMost(p_stats->Attributes[i], OLD_MAX_ATTRIBUTE) ;
    p_old->Level = (T_byte8)IAtMost(p_stats->Level, OLD_MAX_LEVEL) ;
    p_old->Experience = (T_word32)((p_stats->Experience > OLD_MAX_EXPERIENCE) ?
            OLD_MAX_EXPERIENCE : p_stats->Experience) ;
    p_old->ExpNeeded = (T_word32)((p_stats->ExpNeeded > OLD_MAX_NEEDED) ?
            OLD_MAX_NEEDED : p_stats->ExpNeeded) ;
}

static T_void IFromOld(T_playerStats *p_stats, const T_oldStats *p_old)
{
    int i ;

    COPY_SAME(p_stats, p_old, T_oldStats) ;

    p_stats->Health = p_old->Health ;
    p_stats->MaxHealth = p_old->MaxHealth ;
    p_stats->Mana = p_old->Mana ;
    p_stats->MaxMana = p_old->MaxMana ;
    p_stats->RegenHealth = p_old->RegenHealth ;
    p_stats->RegenMana = p_old->RegenMana ;
    p_stats->AttackDamage = p_old->AttackDamage ;
    for (i=0; i<NUM_ATTRIBUTES; i++)
        p_stats->Attributes[i] = p_old->Attributes[i] ;
    p_stats->Level = p_old->Level ;
    p_stats->Experience = p_old->Experience ;
    p_stats->ExpNeeded = p_old->ExpNeeded ;
}

static T_void IExtraName(char *p_name, size_t size, const T_byte8 *filename)
{
    snprintf(p_name, size, "%s.X", (const char *)filename) ;
}

E_Boolean StatsFileWrite(FILE *fp, const T_byte8 *filename,
                         const T_playerStats *p_stats)
{
    static T_extraStats extra ;
    char name[64] ;
    FILE *fextra ;
    E_Boolean success ;
    int i ;

    memset(&extra, 0, sizeof(extra)) ;
    IToOld(&extra.old, p_stats) ;
    success = (fwrite(&extra.old, sizeof(extra.old), 1, fp) == 1) ?
            TRUE : FALSE ;

    memcpy(extra.magic, EXTRA_MAGIC, 4) ;
    extra.level = p_stats->Level ;
    for (i=0; i<NUM_ATTRIBUTES; i++)
        extra.attributes[i] = p_stats->Attributes[i] ;
    extra.experience = p_stats->Experience ;
    extra.needed = p_stats->ExpNeeded ;
    extra.health = p_stats->Health ;
    extra.maxHealth = p_stats->MaxHealth ;
    extra.mana = p_stats->Mana ;
    extra.maxMana = p_stats->MaxMana ;
    extra.regenHealth = p_stats->RegenHealth ;
    extra.regenMana = p_stats->RegenMana ;
    extra.attackDamage = p_stats->AttackDamage ;

    IExtraName(name, sizeof(name), filename) ;
    fextra = fopen(name, "wb") ;
    if (fextra == NULL)
        return FALSE ;
    if (fwrite(&extra, sizeof(extra), 1, fextra) != 1)
        success = FALSE ;
    if (fclose(fextra) != 0)
        success = FALSE ;
    return success ;
}

E_Boolean StatsFileRead(FILE *fp, const T_byte8 *filename,
                        T_playerStats *p_stats)
{
    static T_oldStats old ;
    static T_extraStats extra ;
    char name[64] ;
    FILE *fextra ;
    size_t got = 0 ;
    int i ;

    if (fread(&old, sizeof(old), 1, fp) != 1)
        return FALSE ;
    IFromOld(p_stats, &old) ;

    IExtraName(name, sizeof(name), filename) ;
    fextra = fopen(name, "rb") ;
    if (fextra == NULL)
        return TRUE ;
    got = fread(&extra, sizeof(extra), 1, fextra) ;
    fclose(fextra) ;

    /* Only if nothing has saved over the character since. */
    if ((got != 1) || (memcmp(extra.magic, EXTRA_MAGIC, 4) != 0) ||
            (memcmp(&extra.old, &old, sizeof(old)) != 0))
        return TRUE ;

    p_stats->Level = extra.level ;
    for (i=0; i<NUM_ATTRIBUTES; i++)
        p_stats->Attributes[i] = extra.attributes[i] ;
    p_stats->Experience = extra.experience ;
    p_stats->ExpNeeded = extra.needed ;
    p_stats->Health = extra.health ;
    p_stats->MaxHealth = extra.maxHealth ;
    p_stats->Mana = extra.mana ;
    p_stats->MaxMana = extra.maxMana ;
    p_stats->RegenHealth = extra.regenHealth ;
    p_stats->RegenMana = extra.regenMana ;
    p_stats->AttackDamage = extra.attackDamage ;
    return TRUE ;
}

T_void StatsFileRemoveExtra(const T_byte8 *filename)
{
    char name[64] ;

    IExtraName(name, sizeof(name), filename) ;
    remove(name) ;
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  STATSAVE.C
 *-------------------------------------------------------------------------*/
