#ifndef SDK_SND_SOURCE_INTERNAL_H
#define SDK_SND_SOURCE_INTERNAL_H

#include "type.h"

/* Channel/slot request entry points implemented in sdkSnd.c. */
s32 sdkSndStartSourceStream(s16 channelIndex, s32 source, s16 sourceAux);
s32 sdkSndStartMonoBuffer(s16 channelIndex, s32 source, s32 sourceSize);
s32 sdkSndIsChannelPlaying(s16 channelIndex);

#endif
