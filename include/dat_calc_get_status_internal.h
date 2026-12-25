#ifndef DAT_CALC_GET_STATUS_INTERNAL_H
#define DAT_CALC_GET_STATUS_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Read the complete unit status word. */
u32 datCalcGetBadStatus(struct DatUnit *unit);

#endif
