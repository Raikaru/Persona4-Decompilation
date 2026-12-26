#ifndef SCENE_WORK_PRESENT_API_H
#define SCENE_WORK_PRESENT_API_H

#include "type.h"

/* Record whether the scene work is present, or mark it released. */
void MT_Scene_SetWorkPresentFlag(u8 *task, s32 present);
void MT_Scene_ReleaseWork(u8 *task);

#endif
