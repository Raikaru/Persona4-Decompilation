#ifndef MDL_EFFECT_CHILDREN_API_H
#define MDL_EFFECT_CHILDREN_API_H

#include "type.h"

/* Effect byte-record owner and child transform state; vector/rotation payloads retain distinct types. */
void mdlEffectSetChildPositions(u8 *effect, f32 *value);
void mdlEffectSetChildRotations(u8 *effect, u8 *value);
void mdlEffectSetChildScales(u8 *effect, f32 value);
void mdlEffectUpdateChildren(u8 *effect);
s32 mdlEffectIsFinished(u8 *effect);

#endif
