#ifndef BTL_UI_CALLBACK_API_H
#define BTL_UI_CALLBACK_API_H

#include "type.h"

/* Actual UI callback owner signatures; registration retains its existing callback transport. */
s32 btlUiBeginSequence(void);
void btlMessageDrawTimed(u8 *drawContext, u8 *panel);
s32 btlPacketStepSpriteFrame(u8 *work);

#endif
