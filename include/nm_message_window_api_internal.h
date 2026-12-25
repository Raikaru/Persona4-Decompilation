#ifndef NM_MESSAGE_WINDOW_API_INTERNAL_H
#define NM_MESSAGE_WINDOW_API_INTERNAL_H

#include "type.h"

/* Acquire returns the slot (0..4) or -1 in the owner's measured s64 result. */
s64 nmMesWindowAcquire(void *message);
s32 nmMesWindowResetCurrent(void);
s32 nmMesWindowShowCurrentRecord(s32 recordIndex);

#endif /* NM_MESSAGE_WINDOW_API_INTERNAL_H */
