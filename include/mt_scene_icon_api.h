#ifndef MT_SCENE_ICON_API_H
#define MT_SCENE_ICON_API_H

#include "type.h"

/* Starts the selected icon or its asynchronous loading task for a scene resource ID. */
s32 mtSceneIconSpawnTask(u16 resourceId, s32 iconIndex);

#endif
