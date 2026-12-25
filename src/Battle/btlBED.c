#include "btl_packet_work_callbacks_internal.h"
#include "btl_formation_set_state_internal.h"
#include "h_cdvd_lookup_internal.h"
#include "h_cdvd.h"
#include "h_cdvd_directory_internal.h"
/* Whole-file translation unit (functions contiguous in retail). */
#include "type.h"

typedef struct BtlBedWork BtlBedWork;
struct BtlBedWork
{
    u8 pad[0x630];
    u16 flags;      // 0x630
    u16 count;      // 0x632
    u32 savedRecord;   // 0x634
};

typedef struct BtlBed BtlBed;
struct BtlBed
{
    BtlBedWork* work;   // 0x00
    s32 directoryHandle;        // 0x04
    u8* directoryName;        // 0x08
    u16 loadFlags;        // 0x0C
};

void btlFormationCopyRecord(BtlBedWork* destination, u32 source);
void func_00440b68();
extern void (*jtbl_008873EC[])(void* ptr);
extern char iGpffffa288;
extern char D_00609538[];

/* Count the outstanding BED load, optionally copy its saved formation record,
 * and acquire the directory unless the descriptor requests deferred loading. */
// FUN_001D5CA0
void btlBedCopyRecord(void *workData)
{
    BtlBed *bed = (BtlBed *)workData;
    BtlBedWork* work = bed->work;

    work->count++;
    if ((work->flags & 8) && work->count == 2) {
        btlFormationCopyRecord(work, work->savedRecord);
    }
    if (!(bed->loadFlags & 1)) {
        func_00440b68(&iGpffffa288, D_00609538, 0x499);
        bed->directoryHandle = (s32)H_Cdvd_AcquireDirectory(bed->directoryName, 0);
    } else {
        bed->directoryHandle = 0;
    }
    work->flags |= 1;
}

/* Poll the directory, install its record, and release completed work when the
 * last outstanding load finishes. Returns one only after installation. */
// FUN_001D5D60
u32 btlBedLoad(void *workData)
{
    BtlBed *bed = (BtlBed *)workData;
    BtlBedWork* work = bed->work;
    s32 requestSize;

    if (bed->directoryHandle == 0) {
        func_00440b68(&iGpffffa288, D_00609538, 0x4B1);
        bed->directoryHandle = (s32)H_Cdvd_AcquireDirectory(bed->directoryName, 0);
    }
    if ((s32)H_Cdvd_IsFileLoaded((struct HCdvd *)((u8*)bed->directoryHandle)) != 0) {
        btlFormationCopyRecord(work, H_Cdvd_LookupRequest((s32)bed->directoryName, &requestSize));
        H_Cdvd_Destroy((struct HCdvd *)((u8*)bed->directoryHandle));
        work->flags &= 0xFFFE;
        work->flags |= 2;
        work->count--;
        if ((work->flags & 8) && work->count == 1) {
            btlFormationSetState((s32)(work));
        }
        if (work->count == 0) {
            if (work->flags & 2) {
                btlFormationSetState((s32)(work));
            }
            (*jtbl_008873EC)(work);
        }
        return 1;
    }
    return 0;
}
