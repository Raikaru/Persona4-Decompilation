#ifndef FR_FONT_RASTER_LAYOUT_INTERNAL_H
#define FR_FONT_RASTER_LAYOUT_INTERNAL_H

#include "type.h"
#include "member_access.h"

/* frFontRasterCreateCache allocates a 0x18-byte header and 0x21C-byte
 * entries, whose references word is owned by the glyph acquisition path. */
typedef struct FrFontRasterEntry FrFontRasterEntry;
typedef union FrFontRasterLink {
    u32 bits;
    s32 value;
    u32 *words;
} FrFontRasterLink;
struct FrFontRasterEntry {
    u32 flags;
    u32 key;
    s16 palette;
    union { s16 value; u16 bits; } age;
    FrFontRasterLink bitmap;
    u32 references;
    union { u32 texture; void *rasterPointer; };
    FrFontRasterLink next;
    u8 pixels[0x200];
};
typedef struct FrFontRasterCache {
    s32 count;
    s32 entries;
    FrFontRasterLink activeHead;
    FrFontRasterLink activeTail;
    FrFontRasterLink freeHead;
    FrFontRasterLink freeTail;
} FrFontRasterCache;

typedef char FrFontRasterEntrySizeCheck[sizeof(FrFontRasterEntry) == 0x21C ? 1 : -1];
typedef char FrFontRasterCacheSizeCheck[sizeof(FrFontRasterCache) == 0x18 ? 1 : -1];
typedef char FrFontRasterReferencesCheck[MEMBER_OFFSET(FrFontRasterEntry, references) == 0x10 ? 1 : -1];
typedef char FrFontRasterPixelsCheck[MEMBER_OFFSET(FrFontRasterEntry, pixels) == 0x1C ? 1 : -1];

#endif
