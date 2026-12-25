#ifndef FR_FONT_NODE_MEASURE_API_H
#define FR_FONT_NODE_MEASURE_API_H

#include "type.h"

struct FrFontNode;
/* Width measures the glyph chain and spacing; color stores a complete packed
 * word in each glyph of the guest-address text-run chain. */
s32 frFontNodeWidth(struct FrFontNode *node);
void frFontSetGlyphColor(s32 list, u32 color);

#endif
