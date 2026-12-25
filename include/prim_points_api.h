#ifndef PRIM_POINTS_API_H
#define PRIM_POINTS_API_H

#include "type.h"

/* Packed four-byte colors and two-float positions are read-only arrays;
 * callers use several equivalent local aggregate types. */
void PrimDrawPoints(const void *colors, const void *positions, f32 depth,
                    s32 count, s32 primitiveType, s32 preserveState);

#endif
