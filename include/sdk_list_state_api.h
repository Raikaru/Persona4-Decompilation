#ifndef SDK_LIST_STATE_API_H
#define SDK_LIST_STATE_API_H

#include "type.h"

/* Actual list-state byte-block interfaces; state has the existing SdkListState layout. */
void sdkListStateConfigure(u8 *state, s32 value, s32 itemCount, s32 cursor, s32 scroll);
void sdkListStateSetSecondaryMasks(u8 *state, s32 forward, s32 back, s32 repeatForward, s32 repeatBack);
s32 sdkListStateHandleInput(u8 *state);
void sdkListStateSetActive(u8 *state, s32 value);
void sdkListStateSetRefresh(u8 *state, s32 value);
void sdkListStateSetReservedRows(u8 *state, s32 value);
s32 sdkListStateGetCursor(u8 *state);
s32 sdkListStateGetScroll(u8 *state);

#endif
