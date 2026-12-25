#ifndef H_CDVD_SLOT_INTERNAL_H
#define H_CDVD_SLOT_INTERNAL_H

#include "type.h"
#include "member_access.h"

/* File-device slots are allocated with a 0x90 stride. Open/read/write/seek
 * establish the 64-bit length and position and the descriptor at 0x74. */
typedef struct HCdvdFileSlot {
    s64 length;
    u8 pad08[8];
    s64 position;
    u8 pad18[0x18];
    u32 unk30;
    u8 pad34[4];
    u32 operation;
    u32 active;
    u8 pad40[0x10];
    void *context;
    u8 pad54[0x14];
    u8 *buffer;
    s32 bufferSize;
    u8 pad70[4];
    s32 descriptor;
    u8 pad78[0x18];
} HCdvdFileSlot;

/* The cache attachment copies 0x94 bytes at 0x70 of a 0x110-byte slot.
 * The stream reader addresses its payload pointer/size/cursor at F8/FC/100. */
typedef struct HCdvdMemorySlot {
    u64 length;
    u8 pad08[8];
    u64 position;
    u8 pad18[8];
    u64 unk20;
    u8 pad28[8];
    u32 unk30;
    u8 pad34[4];
    u32 operation;
    u32 active;
    u8 pad40[0xB8];
    u8 *fileMemory;
    s32 fileSize;
    s32 fileOffset;
    u8 pad104[0xC];
} HCdvdMemorySlot;

typedef char HCdvdFileSlotSizeCheck[(sizeof(HCdvdFileSlot) == 0x90) ? 1 : -1];
typedef char HCdvdMemorySlotSizeCheck[(sizeof(HCdvdMemorySlot) == 0x110) ? 1 : -1];
#define H_CDVD_SLOT_OFFSET_CHECK(type, field, offset) \
    typedef char type##_##field##_OffsetCheck[(MEMBER_OFFSET(type, field) == (offset)) ? 1 : -1]
H_CDVD_SLOT_OFFSET_CHECK(HCdvdFileSlot, length, 0x0);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdFileSlot, position, 0x10);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdFileSlot, operation, 0x38);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdFileSlot, active, 0x3c);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdFileSlot, context, 0x50);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdFileSlot, buffer, 0x68);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdFileSlot, bufferSize, 0x6c);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdFileSlot, descriptor, 0x74);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdMemorySlot, length, 0x0);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdMemorySlot, position, 0x10);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdMemorySlot, operation, 0x38);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdMemorySlot, active, 0x3c);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdMemorySlot, fileMemory, 0xf8);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdMemorySlot, fileSize, 0xfc);
H_CDVD_SLOT_OFFSET_CHECK(HCdvdMemorySlot, fileOffset, 0x100);
#undef H_CDVD_SLOT_OFFSET_CHECK

/* Stream callbacks address the cache attachment starting at slot +0x70.
 * Retain that interior base because direct full-slot accesses change retail.
 * Its file triple is shared by read and seek. */
enum { H_CDVD_STREAM_PAYLOAD_OFFSET = 0x70 };
typedef struct HCdvdStreamData {
    u8 reserved[0x88];
    u8 *fileMemory;
    s32 fileSize;
    s32 fileOffset;
} HCdvdStreamData;

#define H_CDVD_STREAM_MEMBER_CHECK(field) \
    typedef char HCdvdStream_##field##_OffsetCheck[(H_CDVD_STREAM_PAYLOAD_OFFSET + MEMBER_OFFSET(HCdvdStreamData, field) == MEMBER_OFFSET(HCdvdMemorySlot, field)) ? 1 : -1]
H_CDVD_STREAM_MEMBER_CHECK(fileMemory);
H_CDVD_STREAM_MEMBER_CHECK(fileSize);
H_CDVD_STREAM_MEMBER_CHECK(fileOffset);
#undef H_CDVD_STREAM_MEMBER_CHECK

#endif
