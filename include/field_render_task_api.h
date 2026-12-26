#ifndef FIELD_RENDER_TASK_API_H
#define FIELD_RENDER_TASK_API_H

#include "type.h"

/* Queue a textured quad using four unsigned color channels. */
void FldRc_QueueScreenQuad(u8 *queue, u8 *quad, f32 left, f32 top,
                           f32 depthOffset, f32 width, f32 height, u8 *color,
                           s32 texture, f32 uMin, f32 vMin, f32 uMax,
                           s32 orientation, f32 vMax);
void FldRc_SetPositionSlotLock(u8 *task, s32 slotIndex, s32 locked);

#endif
