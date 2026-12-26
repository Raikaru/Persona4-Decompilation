#ifndef RESRC_CREATE_INTERNAL_H
#define RESRC_CREATE_INTERNAL_H

#include "type.h"

struct Resrc;
struct ResrcManager;

/* The allocator masks the incoming resource word to its packed 16-bit ID.
 * Its caller retains a full-width argument and receives a record pointer. */
struct Resrc *resrcMngCreateRes(struct ResrcManager *resManager, s32 resTypeId);

/* Return the masked packed light resource ID or zero on failure. */
s32 MT_Scene_CreateResLightChar(u16 resId);
s32 MT_Scene_CreateResLightNpc(u16 resId);

/* Resource creators also return a packed ID in a full result word. */
s32 MT_Scene_CreateObjectRes(u16 resourceId, s32 model, u64 drawMode);
s32 MT_Scene_CreateRes07(u16 resourceId);

#endif
