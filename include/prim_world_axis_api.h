#ifndef PRIM_WORLD_AXIS_API_H
#define PRIM_WORLD_AXIS_API_H

#include "type.h"

struct RwMatrix;
/* Draw three basis axes from the complete world matrix. */
void primAxisLine3D(const struct RwMatrix *mat, f32 length, u32 preserveState);

#endif
