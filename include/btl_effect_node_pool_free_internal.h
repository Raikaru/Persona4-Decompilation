#ifndef BTL_EFFECT_NODE_POOL_FREE_INTERNAL_H
#define BTL_EFFECT_NODE_POOL_FREE_INTERNAL_H

#include "type.h"

struct BtlEffectNodePool;
/* Reset/unlink all 48 nodes and free the pool allocation. */
void btlEffectFreeNodePool(struct BtlEffectNodePool * pool);

#endif
