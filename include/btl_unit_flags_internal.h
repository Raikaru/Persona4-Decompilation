#ifndef BTL_UNIT_FLAGS_INTERNAL_H
#define BTL_UNIT_FLAGS_INTERNAL_H

#include "type.h"

struct BtlUnit;
/* Enable specified unit flags and mark its model state dirty. */
void btlUnitSetFlags(struct BtlUnit * unit, u16 flags);

#endif
