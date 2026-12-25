#ifndef H_CDVD_CACHE_INTERNAL_H
#define H_CDVD_CACHE_INTERNAL_H

#include "type.h"

/* Cache record registered by the ordinary request and archive parsers,
 * consumed by lookup/invalidation, and copied at 0x70 in a stream slot.
 * The SDK owner keeps signed word views for the value/size transport. */
typedef struct HCdvdCache {
    union { u32 isValid; s32 signedValid; };
    union { void *ownerKey; s32 *ownerKeyWords; };
    union { char path[0x80]; u8 name[0x80]; };
    union { void *fileMemory; s32 value; };
    union { u32 fileSize; s32 signedSize; };
    union { u32 fileOffset; s32 signedOffset; };
} HCdvdCache;

void H_Cdvd_RegisterRequest(void *ownerKey, void *fileMemory, u32 fileSize, const char *path);
void H_Cdvd_RegisterArchiveEntry(u8 *ownerKey, u8 *fileMemory, s32 fileSize, u8 *path);

#endif
