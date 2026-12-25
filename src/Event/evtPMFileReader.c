#include "kwln_task_membership_internal.h"
#include "h_cdvd_lookup_internal.h"
#include "h_cdvd_directory_internal.h"
#include "h_cdvd.h"
#include "include_asm.h"
#include "sdk_task_registration.h"
/* Original translation unit evtPMFileReader.c (from __FILE__ assert strings). */
#include "type.h"
#include "evt_movie_internal.h"


/* Section directory: header count at +0x10, 16-byte entries starting at +0x20.
   Kind zero points at the record inspected by evtPMFileReaderGetFirstEntry. */
typedef struct EvtPMSectionHeader {
    u8 pad00[0x10];
    u32 count;
    u8 pad14[0xC];
} EvtPMSectionHeader;
typedef struct EvtPMSectionEntry {
    u32 kind;
    u8 pad04[8];
    u32 offset;
} EvtPMSectionEntry;
typedef struct EvtPMFirstRecord {
    u8 pad00[0x10];
    u32 firstValue;
    u32 secondValue;
    u8 pad18[2];
    u8 byteValue;
    u8 pad1B;
    s16 halfwordValue;
} EvtPMFirstRecord;
/* The same 0x114-byte movie context allocated by evtPolygonMovieAlloc; only
   its secondary-section fields are needed by this scan. */
typedef struct EvtPMScanContext {
    u8 pad00[0x80];
    EvtPMSectionHeader *section;
    EvtPMSectionEntry *entries;
    u8 pad88[8];
    EvtPMFirstRecord *record;
    u8 pad94[0x80];
} EvtPMScanContext;


extern u32 kwlnTaskGetWork(void *task);
extern u8 D_0063C970[];
extern u8 D_0063C990[];
extern char iGpffffa7c0;
extern void evtPolygonMovieFormatNames(s32 frame, s32 variant, u8 *primaryName, u8 *secondaryName, u8 *overlayName, u8 *extraName);
extern void chkmemAllocSiteTag(u8 *file, s32 line);
extern void evtMemAccount(s32 slot, s32 byteCount);
extern void memset(void *dest, s32 value, s32 size);

extern void *(*D_008873F4[])(size_t, size_t, u32);
extern u8 D_00748340[];
extern u8 D_0063CAA0[];
extern s32 evtPMFileReaderTaskUpdate(u8 *task);
extern void evtPMFileReaderTaskDestroy(u8 *task);
extern void datSetFlag(s32 flagId, s32 enabled);
extern void func_00440b68(char *fmt, ...);
extern void (*jtbl_008873EC[])(void *ptr);
extern u8 D_0063C9B0[];
extern u8 D_0063C9D0[];
extern u8 D_0063CA00[];
extern u8 D_0063CA20[];
extern u8 D_0063CA50[];
extern u8 D_0063CA70[];

/* Reader task update: loads the movie's CD files in stages and advances the reader state machine to
 * done (state 7). */
// FUN_002938C0
s32 evtPMFileReaderTaskUpdate(u8 *task) {
    s32 fileSize;
    u8 tableNameA[64];
    u8 tableNameB[64];
    u8 tableNameC[64];
    u8 directoryName[64];
    s32 requestA;
    s32 requestB;
    s32 requestC;
    u16 completionFlag;
    EvtPMReader *reader;
    s32 state;
    s32 ready;

    reader = (EvtPMReader *)kwlnTaskGetWork(task);
    evtPolygonMovieFormatNames(reader->eventId, reader->variantId, tableNameA, tableNameB, tableNameC, directoryName);
    if (reader->loadDirectory != 0) {
        state = reader->state;
        switch ((s32)state) {
        case 0:
            reader->ownedPrimaryTable = 0;
            reader->ownedSecondaryTable = 0;
            reader->ownedOverlayTable = 0;
            reader->primaryTable = 0;
            reader->secondaryTable = 0;
            reader->overlayTable = 0;
            func_00440b68(&iGpffffa7c0, D_0063C970, 0x3F);
            reader->directoryA = (s32)H_Cdvd_AcquireDirectory(directoryName, 1);
            reader->state = 1;
            break;
        case 1:
            if (H_Cdvd_IsFileLoaded((struct HCdvd *)((u8 *)reader->directoryA)) == 1) {
                requestA = H_Cdvd_LookupRequest((s32)tableNameA, &fileSize);
                reader->primaryTable = requestA;
                if (requestA == 0) {
                    reader->ownedPrimaryTable = (s32)evtPolygonMovieAllocDefaultPrimary((s32 **)&reader->primaryTable);
                }
                evtMemAccount(4, fileSize);
                requestB = H_Cdvd_LookupRequest((s32)tableNameB, &fileSize);
                reader->secondaryTable = requestB;
                if (requestB == 0) {
                    reader->ownedSecondaryTable = (s32)evtPolygonMovieAllocDefaultSecondary((s32 **)&reader->secondaryTable);
                }
                evtMemAccount(5, fileSize);
                requestC = H_Cdvd_LookupRequest((s32)tableNameC, &fileSize);
                reader->overlayTable = requestC;
                if (requestC == 0) {
                    reader->ownedOverlayTable = (s32)evtPolygonMovieAllocDefaultOverlay((s32 **)&reader->overlayTable);
                }
                evtMemAccount(6, fileSize);
                reader->state = 7;
            }
            break;
        case 7:
            break;
        }
    } else {
        state = reader->state;
        switch ((s32)state) {
        case 0:
            func_00440b68(&iGpffffa7c0, D_0063C970, 0x6C);
            reader->directoryA = (s32)H_Cdvd_AcquireDirectory(tableNameA, 0);
            reader->state = 1;
            break;
        case 1:
            if (H_Cdvd_IsFileLoaded((struct HCdvd *)((u8 *)reader->directoryA)) == 1) {
                reader->ownedPrimaryTable = 0;
                reader->primaryTable = H_Cdvd_LookupRequest((s32)tableNameA, &fileSize);
                evtMemAccount(4, fileSize);
                reader->state = 2;
            }
            break;
        case 2:
            ready = (reader->useAllocatedTables == 1);
            if (ready != 0) {
                reader->ownedSecondaryTable = (s32)evtPolygonMovieAllocDefaultSecondary((s32 **)&reader->secondaryTable);
                if (reader->secondaryTable == 0) {
                    kAssertFail(D_0063C970, 0x88);
                }
                reader->state = 4;
            } else {
                func_00440b68(&iGpffffa7c0, D_0063C970, 0x8C);
                reader->directoryB = (s32)H_Cdvd_AcquireDirectory(tableNameB, 0);
                reader->state = 3;
            }
            break;
        case 3:
            if (H_Cdvd_IsFileLoaded((struct HCdvd *)((u8 *)reader->directoryB)) == 1) {
                reader->state = 4;
                reader->ownedSecondaryTable = 0;
                reader->secondaryTable = H_Cdvd_LookupRequest((s32)tableNameB, &fileSize);
                evtMemAccount(5, fileSize);
            }
            break;
        case 4:
            ready = (reader->useAllocatedTables == 1);
            if (ready != 0) {
                reader->ownedOverlayTable = (s32)evtPolygonMovieAllocDefaultOverlay((s32 **)&reader->overlayTable);
                if (reader->overlayTable == 0) {
                    kAssertFail(D_0063C970, 0xA4);
                }
                reader->state = 6;
            } else {
                func_00440b68(&iGpffffa7c0, D_0063C970, 0xA8);
                reader->directoryC = (s32)H_Cdvd_AcquireDirectory(tableNameC, 0);
                reader->state = 5;
            }
            break;
        case 5:
            if (H_Cdvd_IsFileLoaded((struct HCdvd *)((u8 *)reader->directoryC)) == 1) {
                reader->state = 6;
                reader->ownedOverlayTable = 0;
                reader->overlayTable = H_Cdvd_LookupRequest((s32)tableNameC, &fileSize);
                evtMemAccount(6, fileSize);
            }
            break;
        case 6:
            reader->completionFlag = 0;
            completionFlag = reader->completionFlag;
            if ((s32)completionFlag > 0) {
                datSetFlag(completionFlag, 1);
            }
            reader->state = 7;
            func_00440b68((char *)D_0063C990);
            break;
        case 7:
            break;
        }
    }
    return 0;
}

// Reader task destroy: destroys the CD requests and flags, frees the reader's sections and releases
// the work block.
// FUN_00293D30
void evtPMFileReaderTaskDestroy(u8 *task) {
    EvtPMReader *reader;
    u16 completionFlag;

    reader = (EvtPMReader *)kwlnTaskGetWork(task);
    completionFlag = reader->completionFlag;
    if ((s32)completionFlag > 0) {
        datSetFlag(completionFlag, 0);
    }
    if (reader->directoryA != 0) {
        H_Cdvd_Destroy((struct HCdvd *)(reader->directoryA));
        reader->directoryA = 0;
        func_00440b68((char *)D_0063C9B0);
    }
    if (reader->ownedPrimaryTable != 0) {
        jtbl_008873EC[0]((void *)reader->ownedPrimaryTable);
        evtMemAccount(4, 0);
        reader->ownedPrimaryTable = 0;
        func_00440b68((char *)D_0063C9D0);
    }
    if (reader->directoryB != 0) {
        H_Cdvd_Destroy((struct HCdvd *)(reader->directoryB));
        reader->directoryB = 0;
        func_00440b68((char *)D_0063CA00);
    }
    if (reader->ownedSecondaryTable != 0) {
        jtbl_008873EC[0]((void *)reader->ownedSecondaryTable);
        evtMemAccount(5, 0);
        reader->ownedSecondaryTable = 0;
        func_00440b68((char *)D_0063CA20);
    }
    if (reader->directoryC != 0) {
        H_Cdvd_Destroy((struct HCdvd *)(reader->directoryC));
        reader->directoryC = 0;
        func_00440b68((char *)D_0063CA50);
    }
    if (reader->ownedOverlayTable != 0) {
        jtbl_008873EC[0]((void *)reader->ownedOverlayTable);
        evtMemAccount(6, 0);
        reader->ownedOverlayTable = 0;
        func_00440b68((char *)D_0063CA70);
    }
    jtbl_008873EC[0](reader);
    evtMemAccount(1, -(s32)sizeof(EvtPMReader));
}

// Creates a 0x40-byte reader with filename ids and table-allocation mode; returns its task handle.
// FUN_00293ED0
s32 evtPMFileReaderCreate(s32 eventId, s32 variantId, s32 value, s32 useAllocatedTables) {
    EvtPMReader *reader;

    chkmemAllocSiteTag(D_00748340, 0x52);
    reader = (EvtPMReader *)D_008873F4[0](1, sizeof(EvtPMReader), 0x40000);
    evtMemAccount(1, sizeof(EvtPMReader));
    memset(reader, 0, sizeof(EvtPMReader));
    reader->eventId = eventId;
    reader->variantId = variantId;
    reader->unk14 = value;
    reader->useAllocatedTables = useAllocatedTables;
    reader->loadDirectory = 0;
    return (s32)kwlnTaskCreate((const void *)(D_0063CAA0), 0xF, 1, 1, evtPMFileReaderTaskUpdate, evtPMFileReaderTaskDestroy, (u8 *)(reader));
}

// Returns 1 when the reader task has finished loading (state 7).
// FUN_00293FC0
s32 evtPMFileReaderIsDone(s32 task) {
    if (kwlnTaskIsLinked((void *)task) == 0) {
        kAssertFail(D_0063C970, 0x123);
    }
    if (((EvtPMReader *)kwlnTaskGetWork((void *)task))->state == 7) {
        return 1;
    }
    return 0;
}

// Returns the reader task's work block; asserts the task is linked.
// FUN_00294040
u8 *evtPMFileReaderGetWork(s32 task) {
    if (kwlnTaskIsLinked((void *)task) == 0) {
        kAssertFail(D_0063C970, 0x131);
    }
    return (u8 *)kwlnTaskGetWork((void *)task);
}

// Returns the first kind-0 record of the reader's table through the output pointers, or 0 when none
// is found or the reader is not done.
// FUN_002940A0
s32 evtPMFileReaderGetFirstEntry(s32 task, s32 *firstValue, s32 *secondValue, s32 *byteValue, s32 *halfwordValue) {
    EvtPMScanContext tableContext;
    EvtPMScanContext *context = &tableContext;
    EvtPMReader *reader;
    s32 entryIndex;
    s32 count;
    EvtPMSectionEntry *entry;
    EvtPMFirstRecord *record;

    memset(context, 0, sizeof(*context));
    if (kwlnTaskIsLinked((void *)task) == 0) {
        kAssertFail((char *)D_0063C970, 0x123);
    }
    if (((EvtPMReader *)kwlnTaskGetWork((void *)task))->state != 7) {
        if (kwlnTaskIsLinked((void *)task) == 0) {
            kAssertFail((char *)D_0063C970, 0x123);
        }
        if (((EvtPMReader *)kwlnTaskGetWork((void *)task))->state != 7) {
            kAssertFail((char *)D_0063C970, 0x143);
        }
        return 0;
    }
    reader = (EvtPMReader *)kwlnTaskGetWork((void *)task);
    context->section = (EvtPMSectionHeader *)reader->secondaryTable;
    if (reader->secondaryTable != 0) {
        context->entries = (EvtPMSectionEntry *)(reader->secondaryTable + (s32)sizeof(EvtPMSectionHeader));
    } else {
        context->entries = NULL;
    }
    entryIndex = 0;
    count = context->section->count;
    for (; entryIndex < count; entryIndex++) {
        entry = context->entries;
        entry = (EvtPMSectionEntry *)((u32)entry + entryIndex * (s32)sizeof(EvtPMSectionEntry));
        switch (entry->kind) {
        case 0:
            record = (EvtPMFirstRecord *)(reader->secondaryTable + entry->offset);
            context->record = record;
            *firstValue = record->firstValue;
            *secondValue = context->record->secondValue;
            *byteValue = context->record->byteValue;
            *halfwordValue = context->record->halfwordValue;
            return 1;
        default:
            break;
        }
    }
    return 0;
}

