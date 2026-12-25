#ifndef MODEL_ACCESS_INTERNAL_H
#define MODEL_ACCESS_INTERNAL_H

#include "rw_types_internal.h"
#include "model_matrix_color_api.h"

/* mdlManager.c: the matrix is the model prefix; the clump is at 0xDC. */
typedef struct Model Model;
void *mdlGetClump(void *model);

#endif
