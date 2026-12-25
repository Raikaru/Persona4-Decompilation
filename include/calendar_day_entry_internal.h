#ifndef CALENDAR_DAY_ENTRY_INTERNAL_H
#define CALENDAR_DAY_ENTRY_INTERNAL_H

#include "type.h"

/* Resolve the current calendar override or sign-extended day-table byte for a day and phase. */
s64 calGetDayEntryByPhase(s32 day, u32 phase);

#endif
