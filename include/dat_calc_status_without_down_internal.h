#ifndef DAT_CALC_STATUS_WITHOUT_DOWN_INTERNAL_H
#define DAT_CALC_STATUS_WITHOUT_DOWN_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Read only the low 20 ailment bits. */
u32 datCalcGetBadStatusNoDown(struct DatUnit *unit);

#endif
