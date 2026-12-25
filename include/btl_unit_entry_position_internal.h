#ifndef BTL_UNIT_ENTRY_POSITION_INTERNAL_H
#define BTL_UNIT_ENTRY_POSITION_INTERNAL_H

#include "type.h"

struct BtlUnit;
struct RwV3d;
/* Return special encounter entry position when available. */
s32 btlUnitGetEntryPosition(struct BtlUnit * unit, struct RwV3d * position);

#endif
