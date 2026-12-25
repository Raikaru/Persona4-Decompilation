#ifndef FIELD_CAMERA_API_INTERNAL_H
#define FIELD_CAMERA_API_INTERNAL_H

#include "type.h"
#include "rw_types_internal.h"

/* Camera task's word address is supplied by the scene frame, with
 * pointer transport at call boundaries. */
void FldCameraAdvanceCurve(u8 *task, s32 mode);
void FldFrame_SetViewOffset(u8 *task, u8 *value);
void FldFrame_SetViewDistance(u8 *task, f32 value);
void fldCameraSetFollowHeight(u8 *task, f32 value);
void FldFrame_SetSlotVector(u8 *task, s32 slotIndex, RwV3d *vector);
void FldCameraUpdateLookAt(u8 *task);

#endif
