#ifndef G_DATA_DATE_INTERNAL_H
#define G_DATA_DATE_INTERNAL_H

#include "type.h"

/* The saved calendar-day index is a signed halfword (g_data.c).
 * Individual calendar callers may promote that value to a word. */
s16 datGetDateIndex(void);

#endif
