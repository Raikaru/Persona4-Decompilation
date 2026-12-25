#ifndef FIELD_RESOURCE_SCENE_API_H
#define FIELD_RESOURCE_SCENE_API_H
#include "type.h"

/* Scene resource creation and vector update preserve guest address words. */
s32 MT_Scene_CreateFldRes(u16 resourceId, s32 model);
void MT_Scene_SetResVector(u8 *resource, s32 vector);
void SceneDraw_SetResVisible(u16 resTypeId, u32 visible);

#endif
