#ifndef BTL_UNIT_CLEAR_MOVE_INTERNAL_H
#define BTL_UNIT_CLEAR_MOVE_INTERNAL_H

#include "type.h"

struct BtlUnit;
/* Clear the active movement state and movement flag. */
void btlUnitClearMoveFlags(struct BtlUnit * unit);

#endif
