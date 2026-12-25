#ifndef SDK_WRAP_WORKER_INTERNAL_H
#define SDK_WRAP_WORKER_INTERNAL_H

#include "type.h"

/* The Sofdec thread setup passes the 8-byte sSfdQueue record to the
 * resource worker. sdkWrapPollRequests writes these same fields through
 * the iGpffffbae0 alias (0x00764BD0): ready at +0 and request at +4. */
typedef struct SdkWrapWorker {
    s16 ready;
    u8 pad2[2];
    u8 *request;
} SdkWrapWorker;

void sdkWrapWorkerThread(SdkWrapWorker *worker);

#endif
