#ifndef MDL_MATRIX_TRANSLATE_API_H
#define MDL_MATRIX_TRANSLATE_API_H

#include "type.h"

struct RwMatrix;
struct RwV3d;
/* Apply a translation to a complete matrix using the combine operation. */
struct RwMatrix *mdlTranslateMatrix(struct RwMatrix *matrix, const struct RwV3d *translation, s32 combineOp);

#endif
