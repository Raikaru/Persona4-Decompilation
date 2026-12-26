#ifndef FR_FONT_GLYPH_MUTATION_API_H
#define FR_FONT_GLYPH_MUTATION_API_H
#include "type.h"
void frFontReplaceGlyphAux(s32 list, u8 oldPalette, u8 newPalette);
void frFontSetNodeId(u32 list, u16 code);
#endif
