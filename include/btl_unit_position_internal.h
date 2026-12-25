#ifndef BTL_UNIT_POSITION_INTERNAL_H
#define BTL_UNIT_POSITION_INTERNAL_H

#include "type.h"

struct BtlUnit;
struct RwV3d;
/* Copy the three-float position and mark the unit transform dirty. */
void btlUnitSetPos(struct BtlUnit *unit, const struct RwV3d *pos);

#endif
