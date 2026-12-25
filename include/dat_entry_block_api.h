#ifndef DAT_ENTRY_BLOCK_API_H
#define DAT_ENTRY_BLOCK_API_H

#include "type.h"
#include "member_access.h"

/* Loader fixes the 0x10-byte header to its two variable-size record arrays. */
typedef struct DatEntryBlock {
    u32 largeCount;
    u32 smallCount;
    union { void *largeRecords; u32 largeAddress; };
    union { u8 *smallRecords; u32 smallAddress; };
} DatEntryBlock;
typedef char DatEntryBlockSize[sizeof(DatEntryBlock) == 0x10 ? 1 : -1];
typedef char DatEntryBlockSmallOffset[MEMBER_OFFSET(DatEntryBlock, smallRecords) == 0xC ? 1 : -1];

void *datCloneEntryBlock(s32 entryIndex);
void datFreeBlock(s32 block);

#endif
