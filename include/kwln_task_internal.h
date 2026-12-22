#ifndef KWLN_TASK_INTERNAL_H
#define KWLN_TASK_INTERNAL_H

#include "sdk_task_registration.h"

/* Same scheduler object as src/Kernel/sdkTask.c. Callbacks receive the
 * allocation supplied to kwlnTaskCreate[Child] through work at offset 0x38. */
struct KwlnTask
{
    union {
        s8 name[0x18]; /* 0x00: copied and terminated by kwlnTaskCreate, compared by the name lookup */
        u8 unk0[0x18];
    };
    s32 nameSum;
    u32 flags;
    union {
        u32 priority; /* 0x20: ascending unsigned scheduler order */
        u8 unk20[4];
        s32 unk20Value; /* signed view retained for the existing status-window procedure use */
    };
    u32 unk24;
    u32 timer;
    u16 startDelay;
    u16 destroyDelay;
    SdkTaskUpdate update;
    SdkTaskDestroy destroy;
    u8 *work;
    struct KwlnTask *listNext;
    struct KwlnTask *listPrev;
    struct KwlnTask *listPrev2;
    struct KwlnTask *parent;
    struct KwlnTask *childList;
    struct KwlnTask *next;
};

#endif
