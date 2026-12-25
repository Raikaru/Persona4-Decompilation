#ifndef BTL_UNIT_CLEAR_FLAGS_INTERNAL_H
#define BTL_UNIT_CLEAR_FLAGS_INTERNAL_H

#include "type.h"

struct BtlUnit;
/* Clear specified unit flags and request model-state refresh. */
void btlUnitClearFlags(struct BtlUnit * unit, u16 flags);

#endif
