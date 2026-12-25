#ifndef BTL_UNIT_SPHERE_TOWARD_INTERNAL_H
#define BTL_UNIT_SPHERE_TOWARD_INTERNAL_H

#include "type.h"

struct BtlUnit;
struct RwV3d;
/* Return the three-float sphere point toward another unit. */
void btlUnitGetSphereCenterTowardTarget(struct BtlUnit * unit, struct BtlUnit * target, struct RwV3d * outPosition);

#endif
