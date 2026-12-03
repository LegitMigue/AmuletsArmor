/****************************************************************************/
/*    FILE:  STATSAVE.H                                                     */
/****************************************************************************/
/* The statistics in a character file.  The file keeps the original layout,
   with every value held within the original's types and limits, and what no
   longer fits goes in a second file beside it (CHDATAnn.X). */
#ifndef _STATSAVE_H_
#define _STATSAVE_H_

#include <stdio.h>
#include "STATS.H"

/* Writes the statistics at the start of the open character file, and the
   file of the larger values. */
E_Boolean StatsFileWrite(FILE *fp, const T_byte8 *filename,
                         const T_playerStats *p_stats) ;

/* Reads them back.  A character saved by the original game, or changed by it
   since, comes back as it is in the character file. */
E_Boolean StatsFileRead(FILE *fp, const T_byte8 *filename,
                        T_playerStats *p_stats) ;

/* Removes the second file of a deleted character. */
T_void StatsFileRemoveExtra(const T_byte8 *filename) ;

#endif
