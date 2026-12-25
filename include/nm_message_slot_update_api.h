#ifndef NM_MESSAGE_SLOT_UPDATE_API_H
#define NM_MESSAGE_SLOT_UPDATE_API_H

#include "type.h"

/* Slot commands take a signed 64-bit index and narrow cursor/result fields. */
void nmMesWindowSetSlotFlag(s64 slotIndex, s8 cursor);
s32 nmMesWindowSetSlotParam(s64 slotIndex, s32 recordIndex);

#endif
