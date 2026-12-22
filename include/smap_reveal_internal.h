#ifndef SMAP_REVEAL_INTERNAL_H
#define SMAP_REVEAL_INTERNAL_H

#include "type.h"

/* One 16-bit reveal mask per field-grid row. */
typedef u16 SMapRevealRows[24];
typedef char SMapRevealRowsSizeCheck[sizeof(SMapRevealRows) == 0x30 ? 1 : -1];

void smapClearRevealTable(void);
s64 smapRevealTestBit(s32 column, s32 row);

#endif
