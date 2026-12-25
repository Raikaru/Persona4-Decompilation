#ifndef BTL_UNIT_GRID_SPHERE_INTERNAL_H
#define BTL_UNIT_GRID_SPHERE_INTERNAL_H

#include "type.h"

struct BtlUnit;
struct RwV3d;
/* Return the unit grid-centered world sphere position. */
void btlUnitGetGridSphereCenter(struct BtlUnit * unit, struct RwV3d * dst);

#endif
