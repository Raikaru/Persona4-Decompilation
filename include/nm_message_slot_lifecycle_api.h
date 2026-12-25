#ifndef NM_MESSAGE_SLOT_LIFECYCLE_API_H
#define NM_MESSAGE_SLOT_LIFECYCLE_API_H

#include "type.h"

/* Slot lifecycle retains the measured signed 64-bit index transport. */
s32 nmMesWindowDestroySlot(s64 slotIndex);
s32 nmMesWindowRestartSlot(s64 slotIndex);

#endif
