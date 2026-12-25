#ifndef DAT_CALC_HAS_SKILL_INTERNAL_H
#define DAT_CALC_HAS_SKILL_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Test the unit skill list for a signed selector. */
s32 datCalcHasSkill(struct DatUnit *unit, s32 skillId);

#endif
