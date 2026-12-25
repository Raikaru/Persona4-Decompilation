#ifndef SDK_SPRITE_FOOTER_API_H
#define SDK_SPRITE_FOOTER_API_H

#include "type.h"
#include "fcl_draw_types.h"

/* Footer drawing receives the shared two-float position aggregate. */
void sdkSpriteDrawFooter(FclVec2 position, f32 depth, u8 alpha, s32 style, s32 packAddress);

#endif
