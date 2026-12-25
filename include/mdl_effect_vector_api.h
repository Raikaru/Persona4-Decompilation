#ifndef MDL_EFFECT_VECTOR_API_H
#define MDL_EFFECT_VECTOR_API_H

#include "type.h"

typedef unsigned int MdlEffectQuad __attribute__((mode(TI)));
/* Copies one complete quadword to caller output and returns the same quadword by value. */
MdlEffectQuad mdlEffectGetPositionVec(s32 object, u32 *output);

#endif
