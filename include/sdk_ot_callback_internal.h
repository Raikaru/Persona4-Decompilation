#ifndef SDK_OT_CALLBACK_INTERNAL_H
#define SDK_OT_CALLBACK_INTERNAL_H

#include "type.h"

/* sdkOtFlushBuckets passes the command payload (+0x1C), its stored
 * guest context word (+0x10 or +0x14), and the callback address itself.
 * Older callbacks consume only a prefix of these arguments, so their
 * storage must retain an erased view. */
typedef void (*SdkOtDrawCallback)(u8 *packet, s32 contextAddress, void *callbackSelf);

#endif
