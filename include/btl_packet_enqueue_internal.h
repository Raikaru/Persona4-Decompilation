#ifndef BTL_PACKET_ENQUEUE_INTERNAL_H
#define BTL_PACKET_ENQUEUE_INTERNAL_H

#include "type.h"

/* Enqueue the packet in the requested list and return its signed UID. */
s64 btlPacketEnqueue(u8 * context, u32 value);

#endif
