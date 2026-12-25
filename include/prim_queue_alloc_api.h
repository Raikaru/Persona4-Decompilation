#ifndef PRIM_QUEUE_ALLOC_API_H
#define PRIM_QUEUE_ALLOC_API_H

#include "type.h"

/* Allocates and clears a 0x30-byte ordering-table command from the queue pool. */
u8 *PrimAllocQueueNode(void);

#endif
