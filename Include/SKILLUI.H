/****************************************************************************/
/*    FILE:  SKILLUI.H                                                      */
/****************************************************************************/
/* The screen of the skill trees, reached from the store. */
#ifndef _SKILLUI_H_
#define _SKILLUI_H_

#include "GENERAL.H"
#include "MOUSEMOD.H"

T_void SkillUIStart(T_word32 formNum) ;
T_void SkillUIEnd(T_void) ;
T_void SkillUIUpdate(T_void) ;
T_void SkillUIHandleMouse(
           E_mouseEvent event,
           T_word16 x,
           T_word16 y,
           T_buttonClick buttons) ;

/* The store, with the button that leads here. */
T_void SkillUIStoreStart(T_word32 formNum) ;
T_void SkillUIStoreEnd(T_void) ;
T_void SkillUIStoreUpdate(T_void) ;
T_void SkillUIStoreHandleMouse(
           E_mouseEvent event,
           T_word16 x,
           T_word16 y,
           T_buttonClick buttons) ;

#endif

/****************************************************************************/
/*    END OF FILE:  SKILLUI.H                                               */
/****************************************************************************/
