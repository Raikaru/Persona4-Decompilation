#ifndef RW_V3D_LENGTH_API_H
#define RW_V3D_LENGTH_API_H

#include "type.h"

struct RwV3d;
/* RenderWare bavector.c / bavector.h: reads the complete XYZ vector. */
f32 RwV3dLength(const struct RwV3d *vector);

#endif
