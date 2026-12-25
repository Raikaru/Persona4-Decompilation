#ifndef BTL_UNIT_CREATE_SHOW_PACKET_INTERNAL_H
#define BTL_UNIT_CREATE_SHOW_PACKET_INTERNAL_H

#include "type.h"

struct BtlPacket;
struct BtlUnit;
/* Shared declaration of the battle routine. */
struct BtlPacket * btlUnitCreateShowPacket(struct BtlUnit * unit);

#endif
