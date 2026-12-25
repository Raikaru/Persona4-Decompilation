#ifndef BTL_SOUND_CREATE_STREAM_PACKET_INTERNAL_H
#define BTL_SOUND_CREATE_STREAM_PACKET_INTERNAL_H

#include "type.h"

struct BtlPacket;
/* Shared declaration of the battle routine. */
struct BtlPacket * btlSoundCreateStreamPacket(u16 channel, const char * streamName);

#endif
