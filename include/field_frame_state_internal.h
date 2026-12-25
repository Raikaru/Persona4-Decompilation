#ifndef FIELD_FRAME_STATE_INTERNAL_H
#define FIELD_FRAME_STATE_INTERNAL_H

#include "type.h"

/* The scene owns D_007D2510 as a 0x18F8-byte word block; callers that
 * address its byte fields retain explicit byte-pointer views. */
s32 *MT_Scene_GetFrameState(void);

#endif
