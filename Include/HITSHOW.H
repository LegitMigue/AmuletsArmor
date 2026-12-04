/* The figures of the blows, over the 3D view: what the player deals, over
   whoever is struck, with a word for criticals, and what the player takes.
   Only for show: nothing here touches the game. */
#ifndef _HITSHOW_H_
#define _HITSHOW_H_

#include "general.h"
#include "OBJECT.H"

/* A blow of the player's on a creature, in hundredths as health is kept.
   critical is what a critical hit multiplies by, in %, or 0 for none. */
T_void HitShowDealt(
           T_3dObject *p_target,
           T_word32 amount,
           T_word32 critical) ;

/* Health the player has just lost. */
T_void HitShowTaken(T_word32 amount) ;

/* Draws them; to be called from the view's overlay. */
T_void HitShowDraw(T_void) ;

T_void HitShowClear(T_void) ;

#endif
