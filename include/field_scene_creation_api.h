#ifndef FIELD_SCENE_CREATION_API_H
#define FIELD_SCENE_CREATION_API_H
#include "type.h"

struct RuntimeVec3;
s32 MT_Scene_CreateModelFldRes(u16 resourceId, s32 model);
void Vpad_BuildRotatedQuad(struct RuntimeVec3 *vertices, const struct RuntimeVec3 *translation, f32 width, f32 depth, f32 angle);

#endif
