#ifndef BTL_PACKET_FIND_UID_INTERNAL_H
#define BTL_PACKET_FIND_UID_INTERNAL_H

#include "type.h"

struct BtlPacket;
/* Find the flagged packet by its masked UID across the packet lists. */
struct BtlPacket * btlUnitRecordFindByUID(u64 uid, u64 mask);

#endif
