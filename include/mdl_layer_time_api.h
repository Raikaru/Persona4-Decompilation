#ifndef MDL_LAYER_TIME_API_H
#define MDL_LAYER_TIME_API_H

#include "type.h"

/* Apply the scaled animation time to the selected layer (low halfword). */
void mdlSetLayerTime(void *model, s32 layer, f32 frameValue);

#endif
