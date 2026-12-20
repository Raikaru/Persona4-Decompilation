#ifndef BTL_PACKET_ALLOC_INTERNAL_H
#define BTL_PACKET_ALLOC_INTERNAL_H

#include "type.h"

/* Allocates the packet header and work payload. The caller selects the typed view. */
u8 *btlPacketAlloc(s32 packetType, s32 workSize);

#endif
