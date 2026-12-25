#ifndef MDL_EFFECT_MATRIX_POSE_API_H
#define MDL_EFFECT_MATRIX_POSE_API_H

#include "type.h"

/* Set the effect pose using a complete matrix byte view. */
void mdlEffectSetMatrixPose(u8 *effect, u8 *matrix);

#endif
