#ifndef BTL_TARGET_YAW_INTERNAL_H
#define BTL_TARGET_YAW_INTERNAL_H

struct RtQuat;
struct RwV3d;
/* Build a quaternion yaw from two 3D positions; heading is zero for coincident XZ points. */
void btlTargetBlendVectors(struct RtQuat *rotation, const struct RwV3d *first, const struct RwV3d *second);

#endif
