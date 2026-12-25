#ifndef BTL_UNIT_MOTION_REQUEST_INTERNAL_H
#define BTL_UNIT_MOTION_REQUEST_INTERNAL_H

#include "type.h"

struct BtlPacket;
struct BtlUnit;
/* Create the motion request packet for a unit and halfword frame count. */
struct BtlPacket * btlUnitCreateMotionRequestPacket(struct BtlUnit * unit, u16 value);

#endif
