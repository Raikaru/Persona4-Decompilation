#ifndef KWLN_TASK_QUERY_INTERNAL_H
#define KWLN_TASK_QUERY_INTERNAL_H

#include "type.h"

/* Implemented in Kernel/sdkTask.c. A task handle refers to the scheduler
 * object; GetWork returns its guest-width work address as a word. */
struct KwlnTask;
struct KwlnTask *kwlnTaskGetTaskByName(const char *name);

s32 kwlnTaskGetState(void *task);
s32 kwlnTaskIsLinked(void *target);
u32 kwlnTaskGetWork(void *task);

#endif
