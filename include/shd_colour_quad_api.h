#ifndef SHD_COLOUR_QUAD_API_H
#define SHD_COLOUR_QUAD_API_H

#include "type.h"

/* shdMisc owns the texture pointer and color-word transport for this draw. */
void shdDrawColourQuad(f32 depth, s32 color, f32 x, f32 y, f32 maskX, f32 maskY,
                      f32 width, f32 height, u8 *texture, s32 drawMask, s32 blendMode);

#endif
