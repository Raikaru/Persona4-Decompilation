#ifndef SDK_LIST_STATE_H
#define SDK_LIST_STATE_H

#include "type.h"

/* The initializer clears exactly 0x2C bytes; setters establish each field. */
typedef struct SdkListState {
    s32 flags;
    u16 primaryForward;
    u16 primaryBack;
    u16 primaryRepeatForward;
    u16 primaryRepeatBack;
    u16 secondaryForward;
    u16 secondaryBack;
    u16 secondaryRepeatForward;
    u16 secondaryRepeatBack;
    s32 visibleRows;
    s32 reservedRows;
    s32 repeatStep; /* Repeat forwards/backwards move scroll by this many rows. */
    s32 itemCount;
    /* A few menu callers consume the low signed halfwords, preserving EE loads. */
    union { s32 cursor; struct { s16 cursorLow; u8 cursorHigh[2]; }; };
    union { s32 scroll; struct { s16 scrollLow; u8 scrollHigh[2]; }; };
} SdkListState;
typedef char SdkListStateSize[sizeof(SdkListState) == 0x2C ? 1 : -1];

#endif
