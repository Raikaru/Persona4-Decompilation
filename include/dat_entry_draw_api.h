#ifndef DAT_ENTRY_DRAW_API_H
#define DAT_ENTRY_DRAW_API_H

#include "type.h"
#include "fcl_draw_types.h"

/* Entry draw functions share the two-float position aggregate by value. */
void datEntryDrawRow(FclVec2 position, f32 depth, u8 opacity, u8 *entry);
void datEntryDrawByKind(FclVec2 position, u8 opacity, void *entry, s32 flags, f32 depth);
void datEntryDrawFlagIcon(FclVec2 position, f32 depth, s32 packedColor, s16 itemId, s32 itemTexture, s32 badgeTexture);

#endif
