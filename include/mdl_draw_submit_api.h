#ifndef MDL_DRAW_SUBMIT_API_H
#define MDL_DRAW_SUBMIT_API_H

#include "type.h"

/* Copy a complete matrix into a caller-owned destination (byte, float, or
 * matrix view). Returns zero if no matrix is available for this index. */
s32 mdlCopyIndexedMatrix(void *model, s32 index, void *destination);

/* Queue the model, its effects, and attached children for drawing. */
void mdlQueueModelForDraw(void *queue, u8 *model);

#endif
