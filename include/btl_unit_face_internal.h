#ifndef BTL_UNIT_FACE_INTERNAL_H
#define BTL_UNIT_FACE_INTERNAL_H

#include "type.h"

struct BtlUnit;
struct RwV3d;
/* Face the supplied target position. */
void btlUnitFaceTarget(struct BtlUnit * unit, const struct RwV3d * target);

#endif
