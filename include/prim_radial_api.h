#ifndef PRIM_RADIAL_API_H
#define PRIM_RADIAL_API_H

#include "type.h"

/* Three screen-space corners around the center; the final word selects
 * whether the primitive draw preserves render state. */
void PrimDrawRadialTriangle(s32 centerX, s32 centerY, u8 *color, s32 radius,
                            f32 angle, f32 depth, s32 preserveState);

#endif
