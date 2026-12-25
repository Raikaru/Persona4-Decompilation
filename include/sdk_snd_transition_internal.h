#ifndef SDK_SND_TRANSITION_INTERNAL_H
#define SDK_SND_TRANSITION_INTERNAL_H

#include "type.h"

/* Implemented in sdkSnd.c. Each request returns 1. */
s32 sdkSndStopMainChannel(void);
s32 sdkSndStopChannel(s16 fadeFrames);
s32 sdkSndFadeOutChannelFrames(s16 channelIndex, s16 requestValue, s32 fadeFrames);
s32 sdkSndRequestTrack(s32 trackId);
s32 sdkSndResetChannel(s16 channelIndex, s32 unusedFlags);

#endif
