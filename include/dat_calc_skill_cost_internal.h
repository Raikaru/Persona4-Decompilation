#ifndef DAT_CALC_SKILL_COST_INTERNAL_H
#define DAT_CALC_SKILL_COST_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Compute the unit-specific skill cost. */
u32 datCalcSkillCost(struct DatUnit *unit, s32 skillId);

#endif
