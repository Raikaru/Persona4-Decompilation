#ifndef FCL_COMBINE_DRAW_API_H
#define FCL_COMBINE_DRAW_API_H

#include "type.h"

/* Combine draw task and choice cursor retain the measured word/handle arguments. */
s32 fclCombineTaskCreate(u8 *parentTask);
s32 fclDrawTaskCreate(s32 parent);
s32 fclDrawIsActive(u8 *task);

#endif
