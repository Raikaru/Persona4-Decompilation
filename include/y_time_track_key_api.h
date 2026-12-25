#ifndef Y_TIME_TRACK_KEY_API_H
#define Y_TIME_TRACK_KEY_API_H

#include "type.h"

/* The key provider takes a guest track address, two coordinate pairs, rate,
 * two unsigned byte arguments and a signed halfword frame duration. The
 * provider stores delay/hold into signed byte lanes and clamps them. */
u32 yTimeTrackAppendKey(s32 track, s32 startX, s32 startY, s32 endX, s32 endY,
                       f32 rate, u8 delay, u8 hold, s16 durationFrames);

#endif
