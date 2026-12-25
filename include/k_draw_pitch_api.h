#ifndef K_DRAW_PITCH_API_H
#define K_DRAW_PITCH_API_H

#include "type.h"

struct RwMatrix;
/* Normalize a complete matrix and extract pitch in degrees. */
f32 KDraw_MatrixPitchDeg(const struct RwMatrix *matrix);

#endif
