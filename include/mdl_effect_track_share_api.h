#ifndef MDL_EFFECT_TRACK_SHARE_API_H
#define MDL_EFFECT_TRACK_SHARE_API_H

#include "type.h"

/* Share the source instance's track resource, then allocate independent playback state. */
u8 *mdlEffectShareTrackInstance(u8 **source);

#endif
