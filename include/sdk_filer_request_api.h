#ifndef SDK_FILER_REQUEST_API_H
#define SDK_FILER_REQUEST_API_H

#include "type.h"

/* Requests point into the 256-slot filer pool. Completion consumes the
 * request and yields a kind-specific resource, not another request. Source and
 * buffer retain signed guest-word transport. Kind 7 carries a schema address. */
u8 *filerEnqueueRequest(s32 kind, const char *name, const char *path,
                        s32 flags, s32 source, s32 buffer, s32 byteCount,
                        const char *cacheName, const void *resultSchema, s32 memoryKind);
u8 *filerTakeCompletedRequest(u8 *request, s32 *completed, s32 *resultValue);

#endif
