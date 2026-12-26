#ifndef SDK_LBOX_WORK_INTERNAL_H
#define SDK_LBOX_WORK_INTERNAL_H

#include "type.h"
#include "member_access.h"
#include "sdk_list_state.h"

/* sdkLboxCreateEx allocates 0x190 bytes; sdkLboxAddEntry allocates 0x22C.
 * The entry setters, layout measurement, linked traversal and list-state
 * reset below use the same two records. */
typedef struct SdkLboxEntry {
    s32 id, type;
    u8 name[0x100];
    u8 text[0x100];
    union { s32 integerValue; u8 *valuePointerBits; };
    f32 floatValue;
    s32 minimum, maximum;
    s32 valueFormat;
    void (*callback)(void *);
    u8 pad220[4];
    s32 previousAddress;
    u8 *next;
} SdkLboxEntry;

typedef struct SdkLboxWork {
    s32 unk00, state, mode, selection, refresh, unk14;
    s32 x, y, width, height;
    s32 cellWidth, lineHeight;
    u8 pad30[0x100];
    u8 *window;
    s32 cursor, scroll;
    s32 visibleRows, count;
    u8 *entries;
    s32 nextId;
    u8 pad14C[8];
    s32 useMeasure;
    s32 (*measure)(u8 *);
    u8 pad15C[8];
    union { u8 list[0x2C]; SdkListState listState; };
} SdkLboxWork;

typedef char SdkLboxEntrySizeCheck[sizeof(SdkLboxEntry) == 0x22C ? 1 : -1];
typedef char SdkLboxWorkSizeCheck[sizeof(SdkLboxWork) == 0x190 ? 1 : -1];
typedef char SdkLboxEntryIntegerOffsetCheck[MEMBER_OFFSET(SdkLboxEntry, integerValue) == 0x208 ? 1 : -1];
typedef char SdkLboxEntryMinOffsetCheck[MEMBER_OFFSET(SdkLboxEntry, minimum) == 0x210 ? 1 : -1];
typedef char SdkLboxEntryMaxOffsetCheck[MEMBER_OFFSET(SdkLboxEntry, maximum) == 0x214 ? 1 : -1];
typedef char SdkLboxEntryCallbackOffsetCheck[MEMBER_OFFSET(SdkLboxEntry, callback) == 0x21C ? 1 : -1];
typedef char SdkLboxEntryNextOffsetCheck[MEMBER_OFFSET(SdkLboxEntry, next) == 0x228 ? 1 : -1];
typedef char SdkLboxWorkCursorOffsetCheck[MEMBER_OFFSET(SdkLboxWork, cursor) == 0x134 ? 1 : -1];
typedef char SdkLboxWorkScrollOffsetCheck[MEMBER_OFFSET(SdkLboxWork, scroll) == 0x138 ? 1 : -1];
typedef char SdkLboxWorkEntriesOffsetCheck[MEMBER_OFFSET(SdkLboxWork, entries) == 0x144 ? 1 : -1];
typedef char SdkLboxWorkListOffsetCheck[MEMBER_OFFSET(SdkLboxWork, listState) == 0x164 ? 1 : -1];
typedef char SdkLboxWorkListSizeCheck[sizeof(SdkListState) == 0x2C ? 1 : -1];

#endif
