#ifndef DAT_WIPE_TEXTURE_API_H
#define DAT_WIPE_TEXTURE_API_H

#include "type.h"

/* The wipe task stores the texture ID as a halfword. */
void datScreenWipeSetTextureId(u8 *task, u16 textureId);

#endif
