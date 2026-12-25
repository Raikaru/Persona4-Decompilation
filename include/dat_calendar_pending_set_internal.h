#ifndef DAT_CALENDAR_PENDING_SET_INTERNAL_H
#define DAT_CALENDAR_PENDING_SET_INTERNAL_H

#include "type.h"

/* Stores the pending signed day, unsigned time byte, and flags word. */
void datSetPendingDateIndex(s16 date);
void datSetPendingTimeSlot(u8 timeSlot);
void datSetPendingFlag(u32 flags);

#endif
