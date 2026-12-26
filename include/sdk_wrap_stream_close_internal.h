#ifndef SDK_WRAP_STREAM_CLOSE_INTERNAL_H
#define SDK_WRAP_STREAM_CLOSE_INTERNAL_H

#include "type.h"

/* Schedules cleanup of a stream handle and its acquired directory. */
s32 sdkWrapStreamCloseCreate(s32 stream, u8 *directory);

#endif
