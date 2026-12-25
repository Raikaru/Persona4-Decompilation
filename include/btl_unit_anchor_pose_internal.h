#ifndef BTL_UNIT_ANCHOR_POSE_INTERNAL_H
#define BTL_UNIT_ANCHOR_POSE_INTERNAL_H

struct BtlUnit;
struct RtQuat;
struct RwV3d;
/* Read grid anchor and optional quaternion facing/target outputs. */
void btlUnitGetAnchorPose(struct BtlUnit *unit, struct RwV3d *outPosition, struct RtQuat *outRotation, struct RwV3d *outTarget);

#endif
