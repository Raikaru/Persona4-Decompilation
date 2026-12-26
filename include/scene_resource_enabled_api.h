#ifndef SCENE_RESOURCE_ENABLED_API_H
#define SCENE_RESOURCE_ENABLED_API_H

#include "type.h"
struct ResrcHeader;

/* Resource transition-pause bit query and updates. */
s32 MT_Scene_IsResEnabled(struct ResrcHeader *resource);
u32 MT_Scene_SetResEnabled(struct ResrcHeader *resource, s32 enabled);
u32 MT_Scene_SetResEnabledById(u32 resTypeId, s32 enabled);

#endif
