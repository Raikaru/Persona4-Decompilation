#ifndef DAT_SCREEN_WIPE_API_H
#define DAT_SCREEN_WIPE_API_H

#include "type.h"

typedef struct Float2 { f32 x, y; } Float2;
void datScreenWipeInit(u8 *task, Float2 *start, Float2 *target);
void datScreenWipeSetTarget(u8 *task, u8 *target);
void datScreenWipeSetColor(u8 *task, s32 color);
void datScreenWipeSetOffset(u8 *task, Float2 offset);

#endif
