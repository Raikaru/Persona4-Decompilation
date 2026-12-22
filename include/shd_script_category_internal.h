#ifndef SHD_SCRIPT_CATEGORY_INTERNAL_H
#define SHD_SCRIPT_CATEGORY_INTERNAL_H

#include "type.h"

/* Start a category-increment child task and return its task handle. */
s32 shdScriptCategoryTaskCreate(u8 *parentTask, s32 categoryIndex, s32 increment);
s32 shdScriptIsCategoryTaskActive(void);

#endif
