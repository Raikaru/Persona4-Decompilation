#ifndef BTL_EFFECT_FIND_ACTION_INTERNAL_H
#define BTL_EFFECT_FIND_ACTION_INTERNAL_H

#include "type.h"

struct BtlAction;
/* Find an active action by character ID, side and excluded-status mask. */
struct BtlAction * btlEffectFindUnitByIdAndStatus(s32 unitId, s32 sideMask, s32 statusMask);

#endif
