#ifndef PRIMITIVE_QUEUE_INTERNAL_H
#define PRIMITIVE_QUEUE_INTERNAL_H

#include "type.h"

/* PrimAllocQueueNode callers install a draw callback at +8 and its payload
 * at +0x10. Field draw commands also install the closing callback at +0x0C.
 * sdkOtFlushBuckets passes node+0x1C, the stored context word, and the
 * callback address itself. The raw slots intentionally carry callbacks
 * including zero-, two-, and three-argument consumers; neither slot is a single
 * C function-pointer type. */
typedef struct PrimQueueNode {
    /* The byte form is retained for existing queue builders. */
    union { u8 pad00[8]; struct { s32 unk00, unk04; }; };
    void *callback;
    void *endCallback;
    union { s32 handle; u8 *data; } argument;
} PrimQueueNode;

/* The world/clump queue constructors return commands with a second context. */
typedef struct PrimQueueDrawNode {
    PrimQueueNode begin;
    union { s32 handle; u8 *data; } endArgument; /* 0x14 */
} PrimQueueDrawNode;

#endif
