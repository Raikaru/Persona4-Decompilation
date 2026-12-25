#ifndef FR_FONT_FLAGS_API_H
#define FR_FONT_FLAGS_API_H

#include "type.h"

/* The global flag word is 16 bits; both operations return its prior value. */
u16 frFontSetFlagBits(s16 bits);
u16 frFontClearFlagBits(u16 bits);

#endif
