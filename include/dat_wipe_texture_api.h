#ifndef DAT_WIPE_TEXTURE_API_H
#define DAT_WIPE_TEXTURE_API_H

#include "type.h"

/* The wipe task stores the texture ID as a halfword. */
u8 *datScreenWipeTaskCreate(s32 parentAddress, s32 textureId);
void datScreenWipeSetTextureId(u8 *task, s32 textureId);

#endif
