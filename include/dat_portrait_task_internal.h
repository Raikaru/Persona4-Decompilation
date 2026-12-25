#ifndef DAT_PORTRAIT_TASK_INTERNAL_H
#define DAT_PORTRAIT_TASK_INTERNAL_H

#include "type.h"

u8 *datPortraitTaskCreate(s32 parentAddress, s64 portraitId, s32 flags);
s32 datPortraitIsLoaded(u8 *task);
s32 datPortraitValue(u8 *task);

#endif
