#ifndef BTL_TARGET_CREATE_TARGET_PACKET_INTERNAL_H
#define BTL_TARGET_CREATE_TARGET_PACKET_INTERNAL_H

#include "type.h"

struct BtlPacket;
/* Shared declaration of the battle routine. */
struct BtlPacket * btlTargetCreateTargetPacket(u32 action, u16 command, u32 argument, u32 extraArgument, u32 flags);

#endif
