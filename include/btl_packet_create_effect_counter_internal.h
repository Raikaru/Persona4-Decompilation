#ifndef BTL_PACKET_CREATE_EFFECT_COUNTER_INTERNAL_H
#define BTL_PACKET_CREATE_EFFECT_COUNTER_INTERNAL_H

#include "type.h"

struct BtlPacket;
/* Shared declaration of the battle routine. */
struct BtlPacket * btlPacketCreateEffectCounter(s32 effect, s32 limit);

#endif
