#ifndef FCL_COMBINE_EVENT_INTERNAL_H
#define FCL_COMBINE_EVENT_INTERNAL_H

#include "type.h"
#include "member_access.h"

/* fclCombineEventTaskCreate allocates this 0x14-byte controller and
 * registers fclCombineEventTaskUpdate. Its signed index selects event
 * group 0x5A, variant index + 1. Task IDs retain their EE word transport.
 * The separate fclCombineEventSceneCreate work has a different layout. */
typedef struct FclCombineEventWork {
    s8 state;
    u8 pad01[3];
    s32 reader;
    s32 eventTask;
    s32 gateTask;
    s8 eventIndex;
    u8 pad11[3];
} FclCombineEventWork;

typedef char FclCombineEventWorkSizeCheck[(sizeof(FclCombineEventWork) == 0x14) ? 1 : -1];
typedef char FclCombineEventReaderCheck[(MEMBER_OFFSET(FclCombineEventWork, reader) == 4) ? 1 : -1];
typedef char FclCombineEventTaskCheck[(MEMBER_OFFSET(FclCombineEventWork, eventTask) == 8) ? 1 : -1];
typedef char FclCombineEventGateCheck[(MEMBER_OFFSET(FclCombineEventWork, gateTask) == 0xC) ? 1 : -1];
typedef char FclCombineEventIndexCheck[(MEMBER_OFFSET(FclCombineEventWork, eventIndex) == 0x10) ? 1 : -1];

s32 fclCombineEventTaskCreate(u8 *parentTask, s8 eventIndex);
s32 fclCombineEventGateCreate(u8 *parentTask, s32 flagId);
s32 fclCombineEventSceneCreate(u8 *parentTask, s32 eventId, s32 eventType);
s32 fclCombineEventTaskUpdate(u8 *task);
void fclCombineEventTaskDestroy(u8 *task);

#endif
