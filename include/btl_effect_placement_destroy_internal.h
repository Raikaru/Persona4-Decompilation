#ifndef BTL_EFFECT_PLACEMENT_DESTROY_INTERNAL_H
#define BTL_EFFECT_PLACEMENT_DESTROY_INTERNAL_H

#include "type.h"

struct BtlEffectPlacement;
/* Reset and unlink the placement node, release optional formation and free allocations. */
void btlEffectDestroyPlacementEntry(struct BtlEffectPlacement * placement);

#endif
