#ifndef FR_FONT_GLYPH_STYLE_API_H
#define FR_FONT_GLYPH_STYLE_API_H

#include "type.h"

/* Style mutations retain the list handle transport and actual byte field widths. */
void frFontSetGlyphAux(s32 list, u8 palette);
void frFontSetListFlag(s32 list, u8 intensity);

#endif
