#ifndef SDK_SPRITE_NODE_INTERNAL_H
#define SDK_SPRITE_NODE_INTERNAL_H

#include "type.h"

/* Allocates a 0x2C-byte sprite sample and stores the resource and record words. */
u8 *sdkSpriteNewNode(u32 packAddress, u32 recordIndex);

#endif
