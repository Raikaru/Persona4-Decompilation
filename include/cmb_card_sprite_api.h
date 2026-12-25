#ifndef CMB_CARD_SPRITE_API_H
#define CMB_CARD_SPRITE_API_H

#include "type.h"

/* A card sprite task owns its directory, draw order, load state and delay. */
u8 *cmbCardEffCreateSprite(u8 *parent, u8 *directory, s8 drawOrder);
void cmbCardEffSetSpriteValue(u8 *task, u16 delay);
s32 cmbCardEffSpriteFileLoaded(u8 *task);

#endif
