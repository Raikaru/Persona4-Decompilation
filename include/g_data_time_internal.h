#ifndef G_DATA_TIME_INTERNAL_H
#define G_DATA_TIME_INTERNAL_H

#include "type.h"

/* The current period is the unsigned saved byte, not a full signed word.
 * Callers may promote it for script and calendar condition arithmetic. */
u8 datGetTimeSlot(void);

#endif
