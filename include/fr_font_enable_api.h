#ifndef FR_FONT_ENABLE_API_H
#define FR_FONT_ENABLE_API_H

#include "type.h"

/* Enable the font node and mark its chain with full intensity. */
struct FrFontNode;

void frFontEnableList(struct FrFontNode *node);

#endif
