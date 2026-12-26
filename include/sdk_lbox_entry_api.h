#ifndef SDK_LBOX_ENTRY_API_H
#define SDK_LBOX_ENTRY_API_H
#include "type.h"
/* The lookup returns a byte view of the owned 0x22C entry, or NULL. */
u8 *sdkLboxFindEntry(u8 *task, s32 key);
void sdkLboxRecalcLayout(u8 *task);
#endif
