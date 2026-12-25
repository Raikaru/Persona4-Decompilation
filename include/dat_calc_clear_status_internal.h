#ifndef DAT_CALC_CLEAR_STATUS_INTERNAL_H
#define DAT_CALC_CLEAR_STATUS_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Clear the requested mask and return the updated status word. */
u32 datCalcClearBadStatus(struct DatUnit *unit, u32 badStatus);

#endif
