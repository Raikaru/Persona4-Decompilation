#ifndef CALENDAR_WINDOW_FLAGS_INTERNAL_H
#define CALENDAR_WINDOW_FLAGS_INTERNAL_H

#include "type.h"

/* Tests the signed day index against the actual seasonal windows and day table. */
s32 calGetDayWindowFlags(s32 day);

#endif
