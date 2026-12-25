#ifndef FR_FONT_SLOT_API_H
#define FR_FONT_SLOT_API_H

#include "type.h"

/* Lay out the requested font slot or release its allocation. */
void frFontLayoutSlotText(u8 index, u8 *context);
void frFontSlotFree(u32 slot);

#endif
