/****************************************************************************/
/*    FILE:  STATSUI.H                                                      */
/****************************************************************************/
/* Pages of detail behind the statistics panel (STS). */
#ifndef _STATSUI_H_
#define _STATSUI_H_

#include "GENERAL.H"

E_Boolean StatsUIShowsDetails(T_void) ;     /* a page other than the sheet */
T_void StatsUIDraw(T_void) ;
T_void StatsUIUpdate(T_void) ;              /* keeps the panel up to date */
E_Boolean StatsUIIsAt(T_word16 x, T_word16 y) ;
T_void StatsUIClick(T_word16 x, T_word16 y) ;
T_void StatsUIFinish(T_void) ;

/* The little boxes of the status bar are narrow for the new limits. */
E_Boolean StatsUIFitsStatusBar(const char *p_text) ;
T_void StatsUIStatusFigure(T_byte8 *p_text, T_word32 now, T_word32 most) ;

#endif

/****************************************************************************/
/*    END OF FILE:  STATSUI.H                                               */
/****************************************************************************/
