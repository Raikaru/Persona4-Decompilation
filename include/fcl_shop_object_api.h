#ifndef FCL_SHOP_OBJECT_API_H
#define FCL_SHOP_OBJECT_API_H

#include "type.h"

/* Shop and item-shop object handles are byte-addressed task pointers, not untyped words. */
s8 fclObjHasStatusFlags(u8 *task);
void fclObjSetAnchorAlphaFull(u8 *task, s32 mode, f32 value);
void fclObjSetHoldTimer(u8 *task, f32 timer, s16 limit);
void fclBustupObjSetAnchorValue(u8 *task, f32 value);
s32 fclBustupObjTestFlagBit(u8 *task, s32 bit);
void fclBustupStartSlide(u8 *task);

#endif
