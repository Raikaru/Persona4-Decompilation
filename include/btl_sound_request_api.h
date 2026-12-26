#ifndef BTL_SOUND_REQUEST_API_H
#define BTL_SOUND_REQUEST_API_H
#include "type.h"
/* Playback channel is loaded as an unsigned halfword and stored unchanged; ID is a signed word. */
s32 btlSoundRequestPlayback(u16 channel, s32 playbackId);
#endif
