#ifndef PRIM_WORLD_SPHERE_API_H
#define PRIM_WORLD_SPHERE_API_H

#include "type.h"

/* Draw sphere lines around the center with packed color and state flag. */
void primSphereLine3D(u8 *center, f32 radius, u8 *color, s32 preserveState);

#endif
