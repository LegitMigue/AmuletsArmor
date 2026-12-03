/****************************************************************************/
/*    FILE:  HORDE.H                                                        */
/****************************************************************************/
/* More monsters on the harder difficulties. */
#ifndef _HORDE_H_
#define _HORDE_H_

#include "GENERAL.H"

/* Surrounds the monsters of the level just loaded with copies of themselves,
   as many as the difficulty asks for and the room around them allows. */
T_void HordeSpawn(T_void) ;

/* Makes a generator of monsters produce more of them, sooner. */
T_void HordeScaleGenerator(
           T_word16 objectType,
           T_word16 *p_timeBetween,
           T_word16 *p_maxObjects,
           T_word16 *p_maxLikeObjects,
           T_sword16 *p_maxGenerate) ;

#endif
