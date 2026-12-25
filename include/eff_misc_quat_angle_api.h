#ifndef EFF_MISC_QUAT_ANGLE_API_H
#define EFF_MISC_QUAT_ANGLE_API_H

#include "type.h"

/* Compute the quaternion angle term using two complete quaternion views. */
f32 effMiscQuatAngle(u8 *firstQuaternion, u8 *secondQuaternion);

#endif
