#include "btl_formation_entry_alloc_internal.h"
#include "dat_calc_random_internal.h"
#include "runtime_debug_site_internal.h"
#include "btl_formation_attach_lifetime_internal.h"
#include "member_access.h"
#include "btl_skill_target_internal.h"
#include "include_asm.h"
#include "type.h"
#include "effect_instance_internal.h"
#include "btl_cond_internal.h"
#include "datCalc_unit_internal.h"
#include "btl_formation_attach_internal.h"
typedef struct BtlPacket BtlPacket;


extern u8 *iGpffffb3ac;
extern u8 *iGpffffb414;
extern u8 *D_0076449C;
extern u32 iGpffffb3b8;

extern u8 D_005DC7D0[];
extern u8 D_00794150[];
extern char D_005DC824[];
extern char D_00794AE0[];
extern char D_00794C00[];
struct RwV3d;
extern f32 btlUnitGetGroupBounds(u32 groupFlags, u32 excludedFlags, struct RwV3d *outCenter,
                          f32 *outTop, f32 *outBottom, u32 options);

extern u8 *(*jtbl_008873E8[])(s32 arg0, s32 arg1);
extern void memset(u8 *, s32, s32);
extern u8 D_00609498[];
extern f32 D_006094B0[];
extern f32 D_006094D0[];
extern u8 D_0060A0E0[];
extern u8 D_0060A0F0[];


extern u8 D_008813B0[];
extern u8 D_00607E50[];
extern u8 D_00609558[];
extern u8 iGpffffa4db;
extern u8 iGpffffa4da;
extern u8 iGpffffa4d9;
extern u8 iGpffffa4d8;

typedef int (*code)();


typedef struct RwV3d RwV3d;
struct RwV3d
{
    f32 x;
    f32 y;
    f32 z;
};

typedef struct RtQuat RtQuat;
struct RtQuat
{
    f32 x;
    f32 y;
    f32 z;
    f32 w;
};

extern f32 D_0060A100[];
extern f32 fGpffff8030;
extern f32 fGpffff803c;
extern f32 fGpffff8110;

/* measured: opt_propagation off keeps the btlCameraFindFormationForCounts loop masks recomputed as
 * retail does. */
#pragma push
#pragma pop
/* Allocate the attachment work prefix plus one handle per table entry from the selected 0x314-byte
 * resource block. */
// FUN_001D41B0
struct BtlAttachWork * btlFormationAllocEntry(struct BtlFormationState * table, s32 tableIndex, struct BtlUnit * unit, struct BtlUnit * target, s32 flags)
{
    u32 unitAddress;
    u32 offset;
    u32 base;
    u8 *result;
    u32 size;

    unitAddress = (u32)unit;
    offset = (u16)tableIndex * 0x314;
    base = (u32)table;
    /* The table consists of 0x314-byte records; only its count is known here. */
    size = ((BtlFormationResourceBlock *)(u8 *)(((s32)offset) + ((s32)base)))->entryCount * 4 + (s32)sizeof(BtlAttachWork);
    chkmemAllocSiteTag(D_00609498, 0x51);
    result = jtbl_008873E8[0](size, 0x40000);
    memset(result, 0, size);
    ((BtlAttachWork *)result)->owner = (u8 *)table;
    ((BtlAttachWork *)result)->table = (u8 *)table + offset + 8;
    ((BtlAttachWork *)result)->count = ((BtlAttachTable *)MEMBER(u8 *, result, BtlAttachWork, table))->count;
    ((BtlAttachWork *)result)->handles = (u8 **)(result + sizeof(BtlAttachWork));
    ((BtlAttachWork *)result)->color = -1;
    ((BtlAttachWork *)result)->unit = (u8 *)unitAddress;
    ((BtlAttachWork *)result)->target = (u8 *)target;
    ((BtlAttachWork *)result)->flags = flags;
    if ((tableIndex & 0xFFFF) == 1) {
        ((BtlAttachWork *)result)->level = (s8)(datCalcRandomBelow(0x64));
    }
    return (BtlAttachWork *)result;
}

