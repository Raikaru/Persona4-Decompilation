#ifndef BTL_CAMERA_FRAME_INTERNAL_H
#define BTL_CAMERA_FRAME_INTERNAL_H
#include "rw_types_internal.h"
#include "member_access.h"

/* The two frame builders fill position plus quaternion in a 0x1C-byte
 * caller-owned pose. Retain the measured four-lane quaternion view used by
 * the camera interpolation arithmetic, rather than importing P3's layout. */
typedef struct BtlFrameQuaternionLanes { f32 x, y, z, w; } BtlFrameQuaternionLanes;
typedef struct BtlFrameQuaternion { BtlFrameQuaternionLanes quat; } BtlFrameQuaternion;
typedef struct BtlCameraFrame { RwV3d pos; BtlFrameQuaternion rot; } BtlCameraFrame;
typedef struct BtlCameraRotationBlend {
    BtlFrameQuaternion first, second;
    f32 scalar;
    s32 flag;
} BtlCameraRotationBlend;
typedef struct BtlCameraPlanePoint { f32 x, y; } BtlCameraPlanePoint;

typedef char BtlFrameQuaternionSizeCheck[(sizeof(BtlFrameQuaternion) == 0x10) ? 1 : -1];
typedef char BtlCameraFrameSizeCheck[(sizeof(BtlCameraFrame) == 0x1C) ? 1 : -1];
typedef char BtlCameraFrameRotationCheck[(MEMBER_OFFSET(BtlCameraFrame, rot) == 0xC) ? 1 : -1];
typedef char BtlCameraRotationBlendSizeCheck[(sizeof(BtlCameraRotationBlend) == 0x28) ? 1 : -1];
typedef char BtlCameraRotationBlendScalarCheck[(MEMBER_OFFSET(BtlCameraRotationBlend, scalar) == 0x20) ? 1 : -1];
typedef char BtlCameraRotationBlendFlagCheck[(MEMBER_OFFSET(BtlCameraRotationBlend, flag) == 0x24) ? 1 : -1];

u32 btlCameraBuildFramePair(u8 *camera, s32 resultCode, s32 useAlternate,
                          BtlCameraFrame *firstOut, BtlCameraFrame *secondOut);
void btlCameraBuildPosePair(u8 *camera, BtlCameraFrame *first, BtlCameraFrame *second);
#endif
