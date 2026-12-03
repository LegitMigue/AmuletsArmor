/****************************************************************************/
/*    FILE:  DIFFUI.H                                                       */
/****************************************************************************/
/* The town screen with the choice of difficulty in its title bar. */
#ifndef _DIFFUI_H_
#define _DIFFUI_H_

#include "GENERAL.H"
#include "MOUSEMOD.H"

T_void DifficultyUITownStart(T_word32 formNum) ;
T_void DifficultyUITownEnd(T_void) ;
T_void DifficultyUITownUpdate(T_void) ;
T_void DifficultyUITownHandleMouse(
           E_mouseEvent event,
           T_word16 x,
           T_word16 y,
           T_buttonClick buttons) ;

#endif

/****************************************************************************/
/*    END OF FILE:  DIFFUI.H                                                */
/****************************************************************************/
