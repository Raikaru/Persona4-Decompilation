#ifndef BTL_UNIT_MOVE_PACKET_API_H
#define BTL_UNIT_MOVE_PACKET_API_H

#include "type.h"

struct BtlPacket;
struct BtlUnit;
struct RwV3d;
/* Create movement packet for the unit, destination, speed and flags. */
struct BtlPacket * btlUnitCreateMovePacket(struct BtlUnit * unit, const struct RwV3d * targetPos, f32 speed, u32 flags);

#endif
