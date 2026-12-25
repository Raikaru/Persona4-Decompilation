#ifndef FR_FONT_RASTER_ENTRY_API_H
#define FR_FONT_RASTER_ENTRY_API_H

#include "type.h"

/* Find or load the glyph raster cache entry by key, decoded bitmap and palette. */
u8 *frFontFindOrLoadEntry(s32 key, u8 *bitmap, s32 palette);

#endif
