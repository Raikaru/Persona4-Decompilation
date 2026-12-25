#ifndef MDL_EFFECT_SCALAR_SAMPLE_API_H
#define MDL_EFFECT_SCALAR_SAMPLE_API_H

#include "type.h"

/* Interpolate the selected scalar-key block at a signed frame/duration. */
f32 mdlEffectSampleScalarKeys(u8 *keys, s32 frame, s32 duration);

#endif
