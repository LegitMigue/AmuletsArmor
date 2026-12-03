/*-------------------------------------------------------------------------*
 * File:  NEWART.H
 *-------------------------------------------------------------------------*/
/**
 * Pictures of their own for the new objects (LOOT.H), read from NEWART.DAT
 * (built by tools/new_icons.py) the first time one is wanted.  Without the
 * file they look like the objects they borrow from, as LootArtType says.
 *
 *<!-----------------------------------------------------------------------*/
#ifndef _NEWART_H_
#define _NEWART_H_

#include "GENERAL.H"

/* The picture of an object type, laid out as a locked object picture (its
   sizes just before it), or NULL if it has none of its own.  Also tells the
   enlarged copies about it. */
T_byte8 *NewArtPicture(T_word16 objectType) ;

/* Has this object type a picture of its own? */
E_Boolean NewArtHas(T_word16 objectType) ;

/* The color table to draw an object's picture with: a picture of its own
   already has its colors. */
#define NewArtColorize(p_obj) \
    (NewArtHas((p_obj)->objectType) ? \
            COLORIZE_TABLE_NONE : ObjectGetColorizeTable(p_obj))

#endif
