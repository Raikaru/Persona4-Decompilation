#ifndef MODEL_MATRIX_COLOR_API_H
#define MODEL_MATRIX_COLOR_API_H

#include "type.h"

struct Model;
struct RwRGBA;
/* The matrix is the prefix of a model; the color setter copies one RGBA. */
void *mdlGetMatrix(void *model);
void mdlSetColor(struct Model *model, const struct RwRGBA *color);

#endif
