#ifndef BTL_UNIT_ROTATE_PACKET_API_H
#define BTL_UNIT_ROTATE_PACKET_API_H

#include "type.h"

struct BtlPacket;
struct BtlUnit;
struct RwV3d;
/* Create a rotation packet for the unit and rotation vector. */
struct BtlPacket * btlUnitCreateRotatePacket(struct BtlUnit * unit, const struct RwV3d * rot, u32 flags);

#endif
