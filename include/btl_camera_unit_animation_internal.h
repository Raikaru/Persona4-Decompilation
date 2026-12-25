#ifndef BTL_CAMERA_UNIT_ANIMATION_INTERNAL_H
#define BTL_CAMERA_UNIT_ANIMATION_INTERNAL_H

#include "type.h"

struct BtlCamera;
struct BtlUnit;
/* Check whether the visible active unit animation has completed. */
s32 btlCameraUnitAnimFinished(struct BtlCamera *camera, struct BtlUnit *unit);

#endif
