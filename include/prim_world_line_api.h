#ifndef PRIM_WORLD_LINE_API_H
#define PRIM_WORLD_LINE_API_H

#include "type.h"

struct RwV3d;
struct RwRGBA;
/* Draw a segment between two world positions with a packed color. */
void primLine3D(const struct RwV3d *startPos, const struct RwV3d *endPos, const struct RwRGBA *color, u32 preserveState);

#endif
