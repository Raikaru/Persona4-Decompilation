#ifndef H_CDVD_NODE_INTERNAL_H
#define H_CDVD_NODE_INTERNAL_H

#include "type.h"

/* The directory request allocator reserves 0x364 bytes. Polling, archive
 * parsing and destruction share this node; the SDK polling owner accesses
 * several guest words through signed views retained below. */
typedef void *ADXF;

typedef struct HCdvd {
    struct HCdvd *prev;
    struct HCdvd *next;
    union { u32 hasExternalMemory; s32 signedHasExternalMemory; };
    union { u32 readState; s32 signedReadState; };
    char path[0x100];
    void *fileMemory;
    void *unalignedFileMemory;
    union { u32 fileSize; s32 signedFileSize; };
    u8 unk_11c[8];
    union { u32 readByteSize; s32 signedReadByteSize; };
    u8 unk_128[0x28];
    union { u32 fileMode; s32 signedFlags; };
    ADXF adxf;
    char fileName[0x100];
    char dir[0x100];
    s16 archiveFileCount;
    s16 refCount;
    s16 pendingDestroyCount;
    s16 readPollCount;
    union {
        u8 unk_360[4];
        struct {
            u16 reserved360;
            s16 classes;
        };
    };
} HCdvd;

#endif
