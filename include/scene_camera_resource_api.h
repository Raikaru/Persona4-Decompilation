#ifndef SCENE_CAMERA_RESOURCE_API_H
#define SCENE_CAMERA_RESOURCE_API_H

#include "type.h"
struct RwV3d;

/* Creates a capture-camera resource; copies the optional 32 parameter bytes
 * and 32 position vectors into resource-owned storage. */
s32 MT_Scene_CreateCameraRes(u16 resourceId, s32 cameraKind, f32 cameraValue,
                            u8 *firstMatrixInput, u8 *secondMatrixInput,
                            u8 *position, f32 nearValue, f32 farValue,
                            s8 *parameters, struct RwV3d *data);

#endif
