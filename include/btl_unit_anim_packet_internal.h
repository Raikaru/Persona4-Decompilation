#ifndef BTL_UNIT_ANIM_PACKET_INTERNAL_H
#define BTL_UNIT_ANIM_PACKET_INTERNAL_H

#include "type.h"

struct BtlPacket;
struct BtlUnit;
/* Allocate the unit animation packet using the signed motion and halfword timing/mode. */
struct BtlPacket * btlUnitCreateAnimPacket(struct BtlUnit * unit, s16 id, u16 blendFrameCount, f32 speed, u16 mode);

#endif
