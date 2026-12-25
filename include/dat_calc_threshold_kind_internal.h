#ifndef DAT_CALC_THRESHOLD_KIND_INTERNAL_H
#define DAT_CALC_THRESHOLD_KIND_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Read the threshold kind from the skill table. */
u16 datCalcThresholdKind(struct DatUnit * unusedUnit, s32 skillId);

#endif
