#ifndef RW_FREELIST_CREATE_INTERNAL_H
#define RW_FREELIST_CREATE_INTERNAL_H
#include "type.h"

struct RwFreeList;
/* Vendor wrapper tail-calls the allocator, forwarding six arguments. */
struct RwFreeList *func_003e1220(s32 entrySize, s32 entriesPerBlock, s32 alignment,
                              s32 blocks, struct RwFreeList *freeList, u32 hint);
/* Underlying FreeListCreate consumes unsigned allocation dimensions. */
struct RwFreeList *func_003e1030(u32 entrySize, u32 entriesPerBlock, u32 alignment,
                              u32 blocks, struct RwFreeList *freeList, u32 hint);
#endif
