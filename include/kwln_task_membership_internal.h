#ifndef KWLN_TASK_MEMBERSHIP_INTERNAL_H
#define KWLN_TASK_MEMBERSHIP_INTERNAL_H

#include "type.h"

/* Implemented in Kernel/sdkTask.c; tests membership in its scheduler lists. */
s32 kwlnTaskIsLinked(void *target);

#endif
