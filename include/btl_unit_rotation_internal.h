#ifndef BTL_UNIT_ROTATION_INTERNAL_H
#define BTL_UNIT_ROTATION_INTERNAL_H

#include "type.h"

struct BtlUnit;
struct RtQuat;
/* Copy the quaternion when rotation is unlocked, then mark transform dirty. */
void btlUnitSetRot(struct BtlUnit *unit, const struct RtQuat *rot);

#endif
