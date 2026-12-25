#ifndef CAMP_MENU_TASK_API_H
#define CAMP_MENU_TASK_API_H

#include "type.h"

/* The camp creation and wipe paths retain the owner's signed task-address words. */
s32 cmpMainTaskCreate(s32 parentTask, s16 flags);
void cmpPersonaStartScreenWipe(s32 task, s32 presetOrColor, s32 initialize, s32 reverse);

#endif
