#ifndef CALENDAR_DATE_RANGE_INTERNAL_H
#define CALENDAR_DATE_RANGE_INTERNAL_H

#include "type.h"

/* Tests the saved day against inclusive calendar endpoints. */
u32 clndIsDateInRange(u32 startMonth, u32 startDay, u32 endMonth, u32 endDay);

#endif
