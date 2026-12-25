#ifndef BTL_EFFECT_NODE_RESET_INTERNAL_H
#define BTL_EFFECT_NODE_RESET_INTERNAL_H

#include "type.h"

struct BtlEffectNode;
/* Release optional effect-node resources and restore default fade state. */
void btlEffectResetEntry(struct BtlEffectNode * node);

#endif
