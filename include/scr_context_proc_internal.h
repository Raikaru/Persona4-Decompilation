#ifndef SCR_CONTEXT_PROC_INTERNAL_H
#define SCR_CONTEXT_PROC_INTERNAL_H

#include "type.h"

/* Current script context is returned as a signed guest-address word. */
s32 scrGetContext(void);
/* Install the procedure address in the task's script work. */
void scrSetTaskProc(void *task, u8 *proc);

#endif
