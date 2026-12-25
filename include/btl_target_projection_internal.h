#ifndef BTL_TARGET_PROJECTION_INTERNAL_H
#define BTL_TARGET_PROJECTION_INTERNAL_H

#include "type.h"

struct RwV3d;
/* Project a three-float world point; on success write two screen coordinates. */
s32 btlTargetFindInRange(const struct RwV3d * position, f32 * output);

#endif
