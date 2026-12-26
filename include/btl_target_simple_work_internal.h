#ifndef BTL_TARGET_SIMPLE_WORK_INTERNAL_H
#define BTL_TARGET_SIMPLE_WORK_INTERNAL_H
#include "type.h"
/* Packet 0x801 allocates eight bytes; command uses lhu, playback ID uses lw. */
typedef struct BtlTargetSimpleWork {
    u16 command;
    u16 pad02;
    s32 playbackId;
} BtlTargetSimpleWork;
typedef char BtlTargetSimpleWorkSizeCheck[sizeof(BtlTargetSimpleWork) == 8 ? 1 : -1];
#endif
