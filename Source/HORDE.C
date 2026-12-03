/*-------------------------------------------------------------------------*
 * File:  HORDE.C
 *-------------------------------------------------------------------------*/
/**
 * Multiplies the monsters on the harder difficulties.  Nothing random is
 * used, so a level loaded twice on one difficulty comes out the same.
 *
 * @addtogroup HORDE
 * @brief More monsters
 * @{
 *
 *<!-----------------------------------------------------------------------*/
#include <stdio.h>
#include "3D_COLLI.H"
#include "3D_IO.H"
#include "3D_VIEW.H"
#include "CRELOGIC.H"
#include "DIFFIC.H"
#include "HORDE.H"
#include "MAP.H"
#include "OBJECT.H"

#define MAX_MONSTERS        250     /* on a level, copies included */
#define MAX_RINGS           4       /* of places tried around a monster */
#define MAX_STEP            24      /* between its floor and a copy's */
#define NUM_DIRECTIONS      16
#define MAX_GENERATED       30000

/* A circle of radius 256. */
static const T_sword16 G_circle[NUM_DIRECTIONS][2] = {
    {  256,    0 }, {  237,   98 }, {  181,  181 }, {   98,  237 },
    {    0,  256 }, {  -98,  237 }, { -181,  181 }, { -237,   98 },
    { -256,    0 }, { -237,  -98 }, { -181, -181 }, {  -98, -237 },
    {    0, -256 }, {   98, -237 }, {  181, -181 }, {  237,  -98 },
} ;

/* The named foes, some with an object of the story: one of each is enough. */
static E_Boolean IIsUnique(T_word16 objectType)
{
    static const T_word16 uniques[] = {
        1010,       /* Apollo */
        1015,       /* Mighty Hunter */
        1032,       /* Exiguus */
        1036,       /* Elmore */
        1037,       /* Momma Dragon */
        37883,      /* Vitorix */
        46075,      /* Jugurtha */
        50158,      /* Elymas */
        54268,      /* Mattan */
    } ;
    T_word16 i ;

    for (i=0; i<sizeof(uniques)/sizeof(uniques[0]); i++)
        if (uniques[i] == objectType)
            return TRUE ;
    return FALSE ;
}

/* A line creatures may not cross but which can be seen through. */
static E_Boolean ICrossesCreatureLine(
                     T_sword16 x1, T_sword16 y1,
                     T_sword16 x2, T_sword16 y2)
{
    T_word16 i ;

    for (i=0; i<G_Num3dLines; i++)
        if (G_3dLineArray[i].flags & LINE_IS_CREATURE_IMPASSIBLE)
            if (Collide3dCheckSegmentHitsSegment(x1, y1, x2, y2, i) != -1)
                return TRUE ;
    return FALSE ;
}

/* Standing over ground that hurts and that the original is not over. */
static E_Boolean IOverWorseGround(T_3dObject *p_obj, T_word16 originalSector)
{
    T_word16 i, sector ;

    for (i=0; i<ObjectGetNumAreaSectors(p_obj); i++) {
        sector = ObjectGetNthAreaSector(p_obj, i) ;
        if ((G_3dSectorInfoArray[sector].damage != 0) &&
                (G_3dSectorInfoArray[sector].damage !=
                        G_3dSectorInfoArray[originalSector].damage))
            return TRUE ;
    }
    return FALSE ;
}

static E_Boolean ITryPlace(T_3dObject *p_original, T_sword16 x, T_sword16 y)
{
    T_3dObject *p_obj ;
    T_sword16 fromX, fromY, floor, originalFloor ;
    T_word16 sector, originalSector ;

    fromX = ObjectGetX16(p_original) ;
    fromY = ObjectGetY16(p_original) ;
    sector = View3dFindSectorNum(x, y) ;
    if (sector >= G_Num3dSectors)
        return FALSE ;
    /* Only somewhere the original could walk to in a straight line. */
    if (Collide3dCheckLineOfSight(fromX, fromY, x, y) ||
            ICrossesCreatureLine(fromX, fromY, x, y))
        return FALSE ;

    p_obj = ObjectCreate() ;
    if (p_obj == NULL)
        return FALSE ;
    ObjectDeclareStatic(p_obj, x, y) ;
    ObjectSetType(p_obj, ObjectGetType(p_original)) ;
    ObjectSetAngle(p_obj, ObjectGetAngle(p_original)) ;
    ObjectSetUpSectors(p_obj) ;
    sector = ObjectGetAreaSector(p_obj) ;
    originalSector = ObjectGetAreaSector(p_original) ;
    floor = MapGetFloorHeight(sector) ;
    originalFloor = MapGetFloorHeight(originalSector) ;
    ObjectSetZ16(p_obj, floor) ;

    if ((floor - originalFloor > MAX_STEP) ||
            (originalFloor - floor > MAX_STEP) ||
            (MapGetCeilingHeight(sector) - floor < ObjectGetHeight(p_obj)) ||
            (MapGetSectorType(sector) != MapGetSectorType(originalSector)) ||
            IOverWorseGround(p_obj, originalSector) ||
            ObjectCheckCollideAny(p_obj, x, y, floor) ||
            ObjectCheckIfCollide(p_obj, ((T_sword32)x) << 16,
                    ((T_sword32)y) << 16, ((T_sword32)floor) << 16)) {
        ObjectDestroy(p_obj) ;
        return FALSE ;
    }

    ObjectSetAccData(p_obj, ObjectGetAccData(p_original)) ;
    ObjectAdd(p_obj) ;
    return TRUE ;
}

static E_Boolean IPlaceCopy(T_3dObject *p_original)
{
    T_sword32 spacing, distance ;
    T_word16 ring, i, direction ;

    spacing = 2 * (T_sword32)ObjectGetRadius(p_original) + 6 ;
    for (ring=1; ring<=MAX_RINGS; ring++) {
        distance = ring * spacing ;
        for (i=0; i<NUM_DIRECTIONS; i++) {
            /* Spread the copies around rather than all to one side. */
            direction = (T_word16)((i * 7) % NUM_DIRECTIONS) ;
            if (ITryPlace(p_original,
                    (T_sword16)(ObjectGetX16(p_original) +
                            (G_circle[direction][0] * distance) / 256),
                    (T_sword16)(ObjectGetY16(p_original) +
                            (G_circle[direction][1] * distance) / 256)))
                return TRUE ;
        }
    }
    return FALSE ;
}

T_void HordeSpawn(T_void)
{
    static T_3dObject *monsters[MAX_MONSTERS] ;
    T_3dObject *p_obj ;
    T_word16 count = 0, total, i ;
    T_word16 multiplier = DifficultyMonsters() ;
    T_word16 owed = 0 ;
    T_word16 placed = 0 ;

    if (multiplier <= 100)
        return ;

    for (p_obj = ObjectsGetFirst(); p_obj; p_obj = ObjectGetNext(p_obj))
        if ((count < MAX_MONSTERS) &&
                !(ObjectGetAttributes(p_obj) & OBJECT_ATTR_INVISIBLE) &&
                CreatureTypeIsMonster(ObjectGetType(p_obj)) &&
                !IIsUnique(ObjectGetType(p_obj)))
            monsters[count++] = p_obj ;

    total = count ;
    for (i=0; i<count; i++) {
        owed += multiplier - 100 ;
        while ((owed >= 100) && (total < MAX_MONSTERS)) {
            owed -= 100 ;
            if (IPlaceCopy(monsters[i])) {
                total++ ;
                placed++ ;
            }
        }
    }
    printf("Horde: %d monsters, %d copies added.\n", count, placed) ;
}

static T_word16 IMore(T_word32 value, T_word16 multiplier)
{
    value = (value * multiplier) / 100 ;
    return (T_word16)((value > MAX_GENERATED) ? MAX_GENERATED : value) ;
}

T_void HordeScaleGenerator(
           T_word16 objectType,
           T_word16 *p_timeBetween,
           T_word16 *p_maxObjects,
           T_word16 *p_maxLikeObjects,
           T_sword16 *p_maxGenerate)
{
    T_word16 multiplier = DifficultyMonsters() ;

    if ((multiplier <= 100) || !CreatureTypeIsMonster(objectType) ||
            IIsUnique(objectType))
        return ;
    if (*p_timeBetween > 1) {
        *p_timeBetween = (T_word16)(((T_word32)*p_timeBetween * 100) /
                multiplier) ;
        if (*p_timeBetween == 0)
            *p_timeBetween = 1 ;
    }
    *p_maxObjects = IMore(*p_maxObjects, multiplier) ;
    *p_maxLikeObjects = IMore(*p_maxLikeObjects, multiplier) ;
    /* -1 is without end already. */
    if (*p_maxGenerate > 0)
        *p_maxGenerate = (T_sword16)IMore(*p_maxGenerate, multiplier) ;
}

/** @} */
/*-------------------------------------------------------------------------*
 * End of File:  HORDE.C
 *-------------------------------------------------------------------------*/
