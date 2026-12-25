#ifndef BTL_UNIT_ATTACHED_SPHERE_INTERNAL_H
#define BTL_UNIT_ATTACHED_SPHERE_INTERNAL_H

#include "type.h"

struct BtlUnit;
struct RwV3d;
/* Return the attached position or transformed sphere center as three floats. */
void btlUnitGetAttachedSphereCenter(struct BtlUnit * context, struct RwV3d * value);

#endif
