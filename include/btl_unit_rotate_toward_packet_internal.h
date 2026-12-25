#ifndef BTL_UNIT_ROTATE_TOWARD_PACKET_INTERNAL_H
#define BTL_UNIT_ROTATE_TOWARD_PACKET_INTERNAL_H

#include "type.h"

struct BtlPacket;
struct BtlUnit;
/* Create the rotate-toward-unit packet using its two unit pointers and flags. */
struct BtlPacket * btlUnitCreateRotateTowardUnitPacket(struct BtlUnit * unit, struct BtlUnit * targetUnit, u32 flags);

#endif
