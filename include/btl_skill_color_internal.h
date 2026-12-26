#ifndef BTL_SKILL_COLOR_INTERNAL_H
#define BTL_SKILL_COLOR_INTERNAL_H
#include "type.h"
/* Skill and unit selector IDs are transported as unsigned halfwords. */
s32 btlMainSkillColorDefault(u16 skill);
void btlMainSkillColorPairDefaultsAlt(u16 skill, s32 *color, s32 *tint);
void btlMainSkillColorPairDefaults(u16 skill, s32 *color, s32 *tint);
s32 btlMainSkillTintDefault(u16 skill);
#endif
