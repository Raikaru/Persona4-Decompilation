#ifndef SDK_FILER_INTERNAL_H
#define SDK_FILER_INTERNAL_H

#include "type.h"
#include "member_access.h"

/* sdkFilerScanDirectory copies and sorts 0x108-byte records after the path. */
typedef struct FilerEntry {
    char name[256];
    s32 type;
    s32 active;
} FilerEntry;

typedef struct FilerTable {
    union { u8 path[256]; s8 signedPath[256]; };
    FilerEntry entries[2000];
    s16 state;
    s16 selection;
    s16 firstVisible;
    s16 entryCount;
} FilerTable;

/* sdkFilerTaskCreate allocates 0x81094 bytes. The update callback writes
 * the selected path and completion state consumed by sdkFilerPollResult. */
typedef struct FilerWork {
    FilerTable table;
    s32 accepted;
    u32 reserved;
    union { s8 result[256]; char resultPath[256]; };
    u8 *chooser;
} FilerWork;

typedef char FilerEntrySizeCheck[(sizeof(FilerEntry) == 0x108) ? 1 : -1];
typedef char FilerTableSizeCheck[(sizeof(FilerTable) == 0x80F88) ? 1 : -1];
typedef char FilerTableStateCheck[(MEMBER_OFFSET(FilerTable, state) == 0x80F80) ? 1 : -1];
typedef char FilerTableSelectionCheck[(MEMBER_OFFSET(FilerTable, selection) == 0x80F82) ? 1 : -1];
typedef char FilerTableFirstVisibleCheck[(MEMBER_OFFSET(FilerTable, firstVisible) == 0x80F84) ? 1 : -1];
typedef char FilerTableCountCheck[(MEMBER_OFFSET(FilerTable, entryCount) == 0x80F86) ? 1 : -1];
typedef char FilerWorkSizeCheck[(sizeof(FilerWork) == 0x81094) ? 1 : -1];
typedef char FilerWorkAcceptedCheck[(MEMBER_OFFSET(FilerWork, accepted) == 0x80F88) ? 1 : -1];
typedef char FilerWorkResultCheck[(MEMBER_OFFSET(FilerWork, resultPath) == 0x80F90) ? 1 : -1];
typedef char FilerWorkChooserCheck[(MEMBER_OFFSET(FilerWork, chooser) == 0x81090) ? 1 : -1];

/* Each of the 256 request pool slots has a word in-use flag followed by
 * this 0x1D8-byte request, cleared by func_004667d0. Result members are
 * selected by kind in func_004669d0; unknown kinds retain offset names. */
typedef struct FilerRequest {
    u8 *next;
    u8 *previous;
    s32 source;
    u8 *operation2Result;
    u8 *operation1Result;
    u8 *operation3Result;
    u8 *operation5Result;
    u8 *operation6Or11Result;
    s32 resultKind;
    char name[128];
    char path[128];
    char cacheName[128];
    s32 state;
    s32 flags;
    s32 kind;
    s32 unk1B0;
    u8 *operation0Result;
    u8 *textureUploadResult;
    u8 *operation4Result;
    s32 byteCount;
    s32 buffer;
    u8 *operation7Result;
    s32 memoryKind;
    u8 *operation8Result;
    s16 waitFrames;
    u8 pad1D6[2];
} FilerRequest;

typedef struct FilerRequestSlot {
    s32 inUse;
    FilerRequest request;
} FilerRequestSlot;

#endif
