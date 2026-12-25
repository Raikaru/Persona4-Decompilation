#ifndef DAT_CALC_DEFAULT_SKILL_INTERNAL_H
#define DAT_CALC_DEFAULT_SKILL_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Retail default skill stub accepts the unit and returns zero. */
s32 datCalcDefaultSkillId(struct DatUnit *unit);

#endif
