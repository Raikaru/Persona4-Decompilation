#ifndef FR_FONT_LIST_API_H
#define FR_FONT_LIST_API_H

#include "type.h"

/* The text-run list is transported as the owner's signed guest word. */
s32 frFontListKeepOrRelease(s32 list);
void frFontMoveListToFloat(s32 list, f32 x, f32 y);

#endif
