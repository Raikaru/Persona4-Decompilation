#ifndef K_DRAW_YAW_INTERNAL_H
#define K_DRAW_YAW_INTERNAL_H

#include "type.h"

/* Normalize the supplied matrix and extract yaw in degrees (k_draw.c). */
struct RwMatrix;
f32 KDraw_MatrixYawDeg(const struct RwMatrix *matrix);

#endif
