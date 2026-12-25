#ifndef BTL_SHUFFLE_CALC_SET_VECTORS_INTERNAL_H
#define BTL_SHUFFLE_CALC_SET_VECTORS_INTERNAL_H

#include "type.h"

struct RwV3d;
/* Shared declaration of the battle routine. */
void btlShuffleCalcSetVectors(u8 * state, u32 duration, struct RwV3d * axis, struct RwV3d * center, struct RwV3d * point, f32 startAngle, f32 endAngle);

#endif
