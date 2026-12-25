#ifndef DAT_CALC_RESOLVE_SKILL_INTERNAL_H
#define DAT_CALC_RESOLVE_SKILL_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Resolve a replacement skill for a unit and base skill. */
s32 datCalcResolveSkillId(struct DatUnit * unit, s32 baseSkill);

#endif
