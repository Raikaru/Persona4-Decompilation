#ifndef RADAR_ANIMATION_INTERNAL_H
#define RADAR_ANIMATION_INTERNAL_H

#include "type.h"

/* Interpolate a MenuSlotAnimation byte block with its frame and mode. */
void radarAnimateValue(u8 *work, s32 frame, s32 mode);

#endif
