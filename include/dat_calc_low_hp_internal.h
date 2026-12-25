#ifndef DAT_CALC_LOW_HP_INTERNAL_H
#define DAT_CALC_LOW_HP_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Word-sized Boolean: current HP is below 26 percent of maximum. */
u32 datCalcIsLowHp(struct DatUnit *unit);

#endif
