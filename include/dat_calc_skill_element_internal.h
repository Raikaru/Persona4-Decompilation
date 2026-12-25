#ifndef DAT_CALC_SKILL_ELEMENT_INTERNAL_H
#define DAT_CALC_SKILL_ELEMENT_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Element index is signed; the skill selector is an unsigned halfword. */
s32 datCalcSkillElement(struct DatUnit *unit, u16 skillId);

#endif
