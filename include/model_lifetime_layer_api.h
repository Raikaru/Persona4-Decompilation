#ifndef MODEL_LIFETIME_LAYER_API_H
#define MODEL_LIFETIME_LAYER_API_H

#include "type.h"

/* The model owner consumes a byte-base address. Layer selection masks its
 * signed argument to a halfword before locating the embedded layer. */
void mdlDestroyModelObject(u8 *model);
void mdlSetLayerWeight(u8 *model, s32 layer, f32 speed);

#endif
