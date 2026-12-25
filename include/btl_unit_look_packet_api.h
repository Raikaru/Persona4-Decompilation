#ifndef BTL_UNIT_LOOK_PACKET_API_H
#define BTL_UNIT_LOOK_PACKET_API_H

#include "type.h"

struct BtlPacket;
struct BtlUnit;
struct RwV3d;
/* Create the look-at packet for a unit and target position. */
struct BtlPacket * btlUnitCreateLookAtPacket(struct BtlUnit * unit, const struct RwV3d * targetPos, u16 flags);

#endif
