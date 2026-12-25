#ifndef PRIM_FLAT_RECTANGLE_API_H
#define PRIM_FLAT_RECTANGLE_API_H

#include "type.h"

/* Draws a packed four-byte color and a four-float rectangle snapshot.
 * Callers use several compatible layouts for those two payloads. */
void PrimDrawFlatRectangle(void *colorData, const void *rectangleData,
                           f32 depth, s32 preserveState);

#endif
