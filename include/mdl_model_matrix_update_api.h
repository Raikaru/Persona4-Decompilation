#ifndef MDL_MODEL_MATRIX_UPDATE_API_H
#define MDL_MODEL_MATRIX_UPDATE_API_H

#include "type.h"

struct Model;
/* Update the model's composed matrix from its current state. */
void mdlUpdateModelMatrix(struct Model *model);

#endif
