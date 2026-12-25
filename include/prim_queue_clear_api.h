#ifndef PRIM_QUEUE_CLEAR_API_H
#define PRIM_QUEUE_CLEAR_API_H

#include "type.h"

/* Clear count consecutive 0x30-byte queue records at the guest address. */
void PrimClearNodes(s32 nodes, s32 count);

#endif
