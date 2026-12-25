#ifndef DAT_CALC_SET_STATUS_INTERNAL_H
#define DAT_CALC_SET_STATUS_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Update ailment/high status bits and return the updated word. */
u32 datCalcSetBadStatus(struct DatUnit *unit, u32 badStatus);

#endif
