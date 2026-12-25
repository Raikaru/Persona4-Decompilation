#ifndef DAT_CALENDAR_PENDING_INTERNAL_H
#define DAT_CALENDAR_PENDING_INTERNAL_H

#include "type.h"

/* The pending day is a signed halfword and pending time is an unsigned byte; current setters use the corresponding widths. */
s16 datGetPendingDateIndex(void);
u8 datGetPendingTimeSlot(void);
void datSetDateIndex(s16 date);
void datSetTimeSlot(u8 timeSlot);

#endif
