#ifndef FCL_TWEEN_COLOR_API_H
#define FCL_TWEEN_COLOR_API_H

#include "type.h"
#include "fcl_color.h"

/* Color transitions share the four-byte FclDrawColor aggregate and actual timing widths. */
void fclObjStartColor(u8 *task, FclDrawColor startColor, FclDrawColor endColor, u8 mode, s16 duration, s64 delay);
void fclSpriteStartColor(u8 *animation, FclDrawColor start, FclDrawColor end, u8 mode, s16 duration, s32 delay);

#endif
