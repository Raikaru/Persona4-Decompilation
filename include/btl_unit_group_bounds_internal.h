#ifndef BTL_UNIT_GROUP_BOUNDS_INTERNAL_H
#define BTL_UNIT_GROUP_BOUNDS_INTERNAL_H

#include "type.h"

struct RwV3d;
/* Compute filtered group center, top/bottom extents and horizontal radius. */
f32 btlUnitGetGroupBounds(u32 groupFlags, u32 excludedFlags, struct RwV3d * outCenter, f32 * outTop, f32 * outBottom, u32 options);

#endif
