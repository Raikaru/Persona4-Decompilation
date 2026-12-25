#ifndef SHD_SKILL_DRAW_API_H
#define SHD_SKILL_DRAW_API_H

#include "fcl_draw_types.h"
#include "fcl_color.h"

/* The data-entry and skill renderers pass the same two-float position by value. */
void ShdSkill_DrawDescriptor(FclVec2 position, f32 scale, u8 alpha, void *descriptor, s32 mode);
void ShdSkill_DrawEntryName(FclVec2 position, f32 scale, u8 alpha, void *descriptor, s32 unusedMode);

void ShdSkill_DrawIcon(FclVec2 position, f32 scale, FclDrawColor color, u16 skill, s32 texture);

#endif
