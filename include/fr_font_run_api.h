#ifndef FR_FONT_RUN_API_H
#define FR_FONT_RUN_API_H

#include "type.h"

/* Text-run list handles retain the signed guest-word transport. */
s32 frFontCountRuns(s32 node);
void frFontMoveListTo(s32 list, s32 x, s32 y);
void frFontExSetScale(s32 font, f32 scale);

#endif
