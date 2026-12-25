#ifndef NLINE_DRAW_SET_API_H
#define NLINE_DRAW_SET_API_H

#include "fcl_draw_types.h"

/* Draw a backdrop set at the two-float screen position. The opacity and
 * set selector are integer words; the depth offset is a float. */
void nLineDrawSet(FclVec2 position, s32 alpha, s32 setIndex, f32 depthOffset);

#endif
