#ifndef K_DRAW_ROLL_API_H
#define K_DRAW_ROLL_API_H

#include "type.h"

struct RwMatrix;
/* Normalize the complete matrix before reading the roll angle in degrees. */
f32 KDraw_MatrixRollDeg(const struct RwMatrix *matrix);

#endif
