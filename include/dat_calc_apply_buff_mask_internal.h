#ifndef DAT_CALC_APPLY_BUFF_MASK_INTERNAL_H
#define DAT_CALC_APPLY_BUFF_MASK_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Apply signed buff delta to the selected stat mask. */
void datCalcApplyBuffMask(struct DatUnit * unit, s32 mask, s64 delta);

#endif
