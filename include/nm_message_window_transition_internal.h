#ifndef NM_MESSAGE_WINDOW_TRANSITION_INTERNAL_H
#define NM_MESSAGE_WINDOW_TRANSITION_INTERNAL_H

#include "type.h"

u32 nmMesWindowCloseCurrent(s32 release);
s32 nmMesWindowSetCurrentParam(s32 recordIndex);
s32 nmMesWindowDestroySlot(s64 slotIndex);
s32 nmMesWindowSetSlotParam(s64 slotIndex, s32 recordIndex);

/* Slot status keeps the signed word argument; the owner narrows to s8
 * when indexing. The cursor setter consumes a s64 slot and signed byte. */
s32 nmMesWindowSlotStatus(s32 slotIndex);
void nmMesWindowSetSlotFlag(s64 slotIndex, s8 cursor);

#endif
