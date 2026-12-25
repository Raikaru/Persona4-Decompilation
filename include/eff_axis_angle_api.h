#ifndef EFF_AXIS_ANGLE_API_H
#define EFF_AXIS_ANGLE_API_H

#include "type.h"

struct RwV3d;
/* Builds the matrix for angle about axis and loads its four VU rows. */
void effMiscAxisAngleVU(const struct RwV3d *axis, f32 angle);

#endif
