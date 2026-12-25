#ifndef DAT_CALC_CLEAR_BLOCK_INTERNAL_H
#define DAT_CALC_CLEAR_BLOCK_INTERNAL_H

#include "type.h"

/* Clear bit 0x200 in the unit flag halfword. */
void datCalcClearStatusBlocked(u16 * unitFlags);

#endif
