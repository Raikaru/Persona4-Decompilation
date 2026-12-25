#ifndef FIELD_SCENE_TASK_API_H
#define FIELD_SCENE_TASK_API_H
#include "type.h"

u8 *FldLmapCreate(u8 *parent, s32 selectedSlot, s32 enableToggle);
s32 K_FldFoodCourt_Create(u8 *parent);
s32 FldLoadTaskIsDone(u8 *task);
u8 FldStepBandValue(s32 stepIndex);
s32 MT_Scene_GetCameraResFirst(void);
s32 MT_Scene_GetCameraResSecond(void);
void FldShadow_SetCasterFlag(u8 *task, s32 disabled);
void FldShadow_SetRingParticles(u8 *task, f32 radius);
void fldFilterBeginTransition(s32 index, u32 type, s32 duration);

#endif
