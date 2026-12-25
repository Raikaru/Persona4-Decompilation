#ifndef BTL_UNIT_COLOR_PACKET_INTERNAL_H
#define BTL_UNIT_COLOR_PACKET_INTERNAL_H

#include "type.h"

struct BtlPacket;
struct BtlUnit;
/* Create a color animation packet with channel word and halfword timing. */
struct BtlPacket * btlUnitCreateColorPacket(struct BtlUnit * unit, u32 targetColor, s16 startFrame, s16 duration, u8 mode, u8 flags);

#endif
