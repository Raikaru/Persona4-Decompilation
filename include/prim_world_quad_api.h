#ifndef PRIM_WORLD_QUAD_API_H
#define PRIM_WORLD_QUAD_API_H

#include "type.h"

struct RwV3d;
struct RwRGBA;
/* Draw a world-space quad at a position, color and size. */
void primQuad3D(const struct RwV3d *pos, const struct RwRGBA *col, f32 size, u32 preserveState);

#endif
