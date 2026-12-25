#ifndef DAT_CALC_DEATH_INTERNAL_H
#define DAT_CALC_DEATH_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Word-sized Boolean: KO status or HP plus signed proposed delta <= 0. */
u32 datCalcIsDead(struct DatUnit *unit, s32 hpDelta);

#endif
