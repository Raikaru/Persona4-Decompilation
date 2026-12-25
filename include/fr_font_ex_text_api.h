#ifndef FR_FONT_EX_TEXT_API_H
#define FR_FONT_EX_TEXT_API_H

#include "type.h"

/* Extended text draws use the signed byte character mode and a string address. */
s32 frFontExDrawTextWithCharWidth(f32 x, f32 y, f32 scale, s32 color, s8 chr, s32 id,
                  const char *str, s32 flags, s32 charWidth);
s32 frFontExDrawTextDeferred(f32 x, f32 y, f32 scale, s32 color, s8 chr, s32 id,
                  const char *str, s32 flags, s32 unused, void *param);

#endif
