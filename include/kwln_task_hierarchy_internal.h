#ifndef KWLN_TASK_HIERARCHY_INTERNAL_H
#define KWLN_TASK_HIERARCHY_INTERNAL_H

#include "type.h"

/* Add the child to the parent task hierarchy (sdkTask.c). */
struct KwlnTask;
void kwlnTaskAddChild(struct KwlnTask *parent, struct KwlnTask *child);

#endif
