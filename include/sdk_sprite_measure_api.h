#ifndef SDK_SPRITE_MEASURE_API_H
#define SDK_SPRITE_MEASURE_API_H

#include "type.h"

/* Sprite width/height use the pack record and the sample's Q12 scale. */
f32 sdkSpriteScaledWidth(u8 *sprite);
f32 sdkSpriteScaledHeight(u8 *sprite);

#endif
