#ifndef BTL_TARGET_QUAT_INTERNAL_H
#define BTL_TARGET_QUAT_INTERNAL_H

#include "type.h"

struct BtlTargetQuaternionHolder;
/* Angle between two four-float quaternions; the holder starts at offset zero. */
f32 btlTargetQuatAngle(struct BtlTargetQuaternionHolder *right, struct BtlTargetQuaternionHolder *left);

#endif
