#ifndef MDL_MODEL_LOOK_API_H
#define MDL_MODEL_LOOK_API_H

#include "type.h"

struct RwV3d;
/* Request look-state processing or assign the target vector and target mode. */
void mdlSetLookAtRequested(void *model);
void mdlSetLookAtTargetPoint(void *model, struct RwV3d *target);

#endif
