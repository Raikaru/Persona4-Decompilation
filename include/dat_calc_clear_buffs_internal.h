#ifndef DAT_CALC_CLEAR_BUFFS_INTERNAL_H
#define DAT_CALC_CLEAR_BUFFS_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Clear the 24 packed buff levels and their flag bits. */
void datCalcClearAllBuffs(struct DatUnit *unit);

#endif
