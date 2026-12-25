#ifndef SDK_SPRITE_LOOKUP_INTERNAL_H
#define SDK_SPRITE_LOOKUP_INTERNAL_H

#include "type.h"

/* Search the registered sprite resource list by its exact stored name.
 * Returns the resource node, or NULL if absent. */
u8 *resourceFindByName(char *name);

#endif
