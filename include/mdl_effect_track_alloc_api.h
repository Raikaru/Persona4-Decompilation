#ifndef MDL_EFFECT_TRACK_ALLOC_API_H
#define MDL_EFFECT_TRACK_ALLOC_API_H

#include "type.h"

/* Allocate the emitter, samples, parameter copies and subtype state.
 * The kind is a halfword; sample counts enter the owner's signed arithmetic. */
u8 *mdlEffectAllocateTrackPath(u16 kind, s32 primaryCount, u8 *parameters);

#endif
