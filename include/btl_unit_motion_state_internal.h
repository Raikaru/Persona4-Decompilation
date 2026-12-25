#ifndef BTL_UNIT_MOTION_STATE_INTERNAL_H
#define BTL_UNIT_MOTION_STATE_INTERNAL_H

#include "type.h"

struct BtlUnit;
/* Return the signed current motion as a word if active; zero otherwise. */
s32 btlUnitGetMotionState(struct BtlUnit *unit);

#endif
