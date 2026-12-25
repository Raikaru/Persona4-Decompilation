#ifndef NM_MESSAGE_SLOT_API_H
#define NM_MESSAGE_SLOT_API_H

#include "type.h"

/* Acquire returns slot 0..4 or -1 as the measured s64 result.
 * Status keeps a signed word argument and narrows to s8 when indexing. */
s64 nmMesWindowAcquire(void *message);
s32 nmMesWindowSlotStatus(s32 slotIndex);

#endif
