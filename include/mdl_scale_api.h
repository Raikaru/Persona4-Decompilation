#ifndef MDL_SCALE_API_H
#define MDL_SCALE_API_H

#include "type.h"

struct Model;
struct RwV3d;
/* mdlManager.c applies the vector to the model matrix using the combine operation. */
void mdlScale(struct Model *model, const struct RwV3d *scale, s32 combineOp);

#endif
