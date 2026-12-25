#ifndef FIELD_SCENE_QUERY_API_H
#define FIELD_SCENE_QUERY_API_H

#include "type.h"

u32 MT_Scene_GetTotalResInList(u32 resType);
/* Find the requested frame in the allocated field resource, returning its
 * guest address and separately storing the flags. */
s32 FldResource_FindFrameForId(u8 *resource, s32 entryId, s32 *flagsOut);
s32 FldRc_CreateTransitionTask(u8 *parent, s32 mode);

#endif
