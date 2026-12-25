#ifndef RW_V2D_LENGTH_API_H
#define RW_V2D_LENGTH_API_H

#include "type.h"

struct RwV2d;
/* RenderWare SDK reads both components of a two-dimensional vector. */
f32 RwV2dLength(const struct RwV2d *vector);

#endif
