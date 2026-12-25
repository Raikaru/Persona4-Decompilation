#ifndef NM_MESSAGE_WINDOW_TRANSITION_INTERNAL_H
#define NM_MESSAGE_WINDOW_TRANSITION_INTERNAL_H

#include "type.h"
#include "nm_message_slot_api.h"

u32 nmMesWindowCloseCurrent(s32 release);
s32 nmMesWindowSetCurrentParam(s32 recordIndex);
s32 nmMesWindowDestroySlot(s64 slotIndex);
s32 nmMesWindowSetSlotParam(s64 slotIndex, s32 recordIndex);

/* The cursor setter consumes a s64 slot and signed byte. */
void nmMesWindowSetSlotFlag(s64 slotIndex, s8 cursor);

#endif
