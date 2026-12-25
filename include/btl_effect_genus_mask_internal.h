#ifndef BTL_EFFECT_GENUS_MASK_INTERNAL_H
#define BTL_EFFECT_GENUS_MASK_INTERNAL_H

#include "type.h"

struct BtlTargetSelection;
/* Read each selected action and combine its unit genus bits. */
u32 btlEffectCollectGenusMask(struct BtlTargetSelection * selection);

#endif
