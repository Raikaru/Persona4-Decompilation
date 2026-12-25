#ifndef MDL_EFFECT_TRACK_CREATE_API_H
#define MDL_EFFECT_TRACK_CREATE_API_H

#include "type.h"

/* Load the resource at the guest source address and return its allocated
 * playback instance. */
u8 *mdlEffectCreateTrackInstance(s32 source);

#endif
