#ifndef K_FLD_FRAME_INTERNAL_H
#define K_FLD_FRAME_INTERNAL_H

#include "type.h"
#include "rw_types_internal.h"

extern void FldFrameTask_SetPosition(u8 *task, u8 *position);
extern void FldFrameTask_UpdateTile(u8 *task);
extern void FldFrameTask_SetFlags(u8 *task, s32 flags);
extern f32 FldFrameTask_GetHeight(u8 *task);
extern void FldFrameTask_SetHeight(u8 *task, f32 height);

extern s32 K_FldFrame_IsPointInTriangle(f32 *point, f32 **vertices, f32 *normal);

/* line contains two points; a miss leaves the three-component hit point unchanged. */
extern u32 FldFrame_RaycastSelectedWorld(const RwV3d* line, RwV3d* hitPointDst);

#endif
