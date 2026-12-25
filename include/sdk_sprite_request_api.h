#ifndef SDK_SPRITE_REQUEST_API_H
#define SDK_SPRITE_REQUEST_API_H

#include "type.h"

/* Enqueues a sprite-pack load by name and returns the pending pack address. */
u8 *sdkSpriteRequestLoad(const char *name);

#endif
