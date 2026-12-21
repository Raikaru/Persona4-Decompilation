#ifndef SDK_PAK_INTERNAL_H
#define SDK_PAK_INTERNAL_H

#include "type.h"

/* Directory opener and archive-entry streamers share this request. The
 * registration scan uses signed bytes in the second half of the path. */
typedef struct SdkPakRequest {
    u8 *unk0;
    u8 *next;
    s32 state;
    s32 entryCount;
    s32 directoryAddress;
    s32 unk14;
    union { u8 path[0x200]; s8 signedPath[0x200]; };
    s32 handle;
    s32 headerAddress;
} SdkPakRequest;

/* movieLoadStep passes this same node to sdkPakStartEntryLoad and consumes
 * its handles and entry addresses. Their range checks remain distinct. */
typedef struct SdkPakReader {
    u8 pad00[4];
    struct SdkPakReader *next;
    u8 *package;
    s32 state;
    s32 handles[10];
    s32 *entryAddresses;
    s32 firstEntry;
    s32 lastEntry;
    s32 nextEntry;
} SdkPakReader;

s32 sdkPakStartEntryLoad(u8 *reader, s32 handleIndex);

#endif
