#ifndef MDL_EFFECT_TREE_DESTROY_API_H
#define MDL_EFFECT_TREE_DESTROY_API_H

#include "type.h"

/* Releases the root and owned child nodes, dispatching each owned primitive
 * through its kind-specific destructor before freeing backing allocations. */
void mdlEffectDestroyWithNodes(u8 *effect);

#endif
