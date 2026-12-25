#ifndef DAT_CALC_SKILL_EFFECT_FLAGS_INTERNAL_H
#define DAT_CALC_SKILL_EFFECT_FLAGS_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Return skill effect flags for the source and target units. */
s32 datCalcSkillEffectFlags(s32 skillId, struct DatUnit * source, struct DatUnit * target, s32 options);

#endif
