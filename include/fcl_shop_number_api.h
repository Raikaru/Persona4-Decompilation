#ifndef FCL_SHOP_NUMBER_API_H
#define FCL_SHOP_NUMBER_API_H

#include "type.h"
#include "fcl_draw_types.h"
#include "fcl_color.h"

/* Draw a right-aligned number using the shared two-float position and RGBA byte aggregate. */
void fclShopDrawNumber(FclVec2 position, f32 depth, FclDrawColor color, u32 inputNumber, s16 glyphBase, void *spriteResource, s32 style);

#endif
