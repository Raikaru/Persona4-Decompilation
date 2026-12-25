#ifndef CALENDAR_DATE_MATH_INTERNAL_H
#define CALENDAR_DATE_MATH_INTERNAL_H

#include "type.h"

/* Date arithmetic consumes signed day/month words and writes signed word month/day outputs. */
void calSplitDayOfYear(s32 dateIndex, s32 *monthOut, s32 *dayOut);
s32 calDayOfYearFromMonthDay(s32 month, s32 day);
s32 calIsDayInRange(s32 dateIndex, s32 startMonth, s32 startDay, s32 endMonth, s32 endDay);
s32 calGetWeekdayOfDay(s32 dateIndex);

#endif
