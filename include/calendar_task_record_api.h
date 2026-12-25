#ifndef CALENDAR_TASK_RECORD_API_H
#define CALENDAR_TASK_RECORD_API_H

#include "type.h"

/* Calendar task record state and request flags, owner 00120EE0. */
s32 taskRecordIsDone(void *task);
void taskRecordRequestPrimary(void *task);
void taskRecordRequestSecondary(void *task);

#endif
