#ifndef DAT_CALC_THRESHOLD_TRIGGER_INTERNAL_H
#define DAT_CALC_THRESHOLD_TRIGGER_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Word-sized threshold outcome for the selected skill. */
s32 datCalcThresholdTrigger(struct DatUnit *unit, s32 skillId);

#endif
