#ifndef MDL_LOOK_CONTROLLER_API_H
#define MDL_LOOK_CONTROLLER_API_H

#include "type.h"

struct RwV3d;
/* Model look-controller state stays in its existing embedded layer record. */
void mdlSetBlendWeight(void *model, f32 value);
void mdlSetLookAtDirection(void *model, struct RwV3d *direction);
void mdlSetTrackScaleRange(void *model, f32 yawOffset, f32 pitchOffset);
void *mdlGetLookAtSubobject(void *model);
s32 mdlHasActiveMode(void *model);

#endif
