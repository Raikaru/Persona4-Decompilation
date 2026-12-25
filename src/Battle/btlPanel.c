#include "sdk_sprite_create_api.h"
#include "sdk_sprite_lookup_internal.h"
#include "h_maestro_internal.h"
#include "h_cdvd_directory_internal.h"
#include "h_cdvd_readsync_internal.h"
#include "g_data_internal.h"
#include "include_asm.h"
/* Original translation unit btlPanel.c (from __FILE__ assert strings). */
#include "type.h"
#include "btl_effect_internal.h"
#include "h_cdvd_internal.h"
typedef struct BtlPanel BtlPanel;
struct BtlPanel
{
    u8* records;    // 0x00
    u8 pad4[0x30];
    s32 field34;    // 0x34
    u8 pad38[4];
    s16 state;      // 0x3C
    s16 index;      // 0x3E
};

s32 btlUnitFindInSideById(s32 genus, s32 characterId);
extern u32 kwlnTaskGetWork(void* task);
extern char iGpffffa578;
extern s32 iGpffffa570;
extern char D_00626780[];
extern u8 D_00626790[];
extern u8 D_006267B0[];
extern u32 D_00626720[];
extern u8* btlPacketAlloc(s32 packetType, s32 workSize);
void memset(void* dst, s32 value, u32 size);
s32 TnUploadStream(u8 *stream);
extern s32 iGpffffb470;
extern u8 D_006267D0[];


typedef struct {
    u32 flags;
    u8 pad04[0x28];
    s32 resources[16];
} BtlPanelResources;

/* Incrementally load party/common sprites, release the archive, and publish panel readiness. The
 * panel index is reloaded after readiness callbacks; the last four resource handles are looked up
 * after the twelve streamed entries finish. */
// FUN_00202890
s32 btlPanelIsEnabled(void* panelData)
{
    BtlPanel* panel = (BtlPanel*)panelData;
    BtlPanelResources* resources = (BtlPanelResources*)kwlnTaskGetWork((void*)panel->field34);
    s16 done = 0;
    s32 index;
    u8* archive;

    switch (panel->state) {
    case 0:
        archive = panel->records;
        if (archive == NULL) {
            if (datGetFlag(0x1438) == 0) {
                func_00440b68(&iGpffffa578, D_00626780, 0x532);
                panel->records = H_Cdvd_AcquireDirectory(D_00626790, 1);
            } else {
                func_00440b68(&iGpffffa578, D_00626780, 0x534);
                panel->records = H_Cdvd_AcquireDirectory(D_006267B0, 1);
            }
            goto check;
        }
        if (H_Cdvd_IsFileLoaded((HCdvd *)archive) != 0) {
            panel->state = 1;
        case 1:
            index = panel->index;
            if (resources->resources[panel->index] == 0) {
                if (index < 8) {
                    if (btlUnitFindInSideById(0, (index + 1) & 0xFFFF) != 0) {
                        if (datGetFlag(0x1438) == 0 || index != 0) {
                            resources->resources[index] = (s32)sdkSpriteCreateFromName((const char *)(D_00626720[index]));
                        } else {
                            resources->resources[index] = (s32)sdkSpriteCreateFromName((const char *)(iGpffffa570));
                        }
                    } else {
                        resources->resources[index] = 0;
                        panel->index++;
                    }
                } else if (index < 0xC) {
                    resources->resources[index] = (s32)sdkSpriteCreateFromName((const char *)(D_00626720[index]));
                }
            } else if (hMaestroDecodeIsReady((s16 *)(resources->resources[panel->index])) != 0) {
                if (++panel->index == 0xC) {
                    H_Cdvd_Destroy((HCdvd *)panel->records);
                    panel->records = NULL;
                    done = 0xC;
                }
            }
        }
        break;
    default:
        break;
    }
check:
    if (done == 0xC) {
        for (index = 0xC; index < 0x10; index++) {
            ((BtlPanelResources *)(u8 *)resources)->resources[index] = (s32)resourceFindByName((char *)D_00626720[index]);
        }
        resources->flags |= 1;
        return 1;
    }
    return 0;
}


// FUN_00202B60
s32 btlPanelIsEnabled(void* panelData);

/* Create the panel resource loader packet, clear its work, and associate it with the owning task. */
u8* btlPanelCreatePacket(s32 ownerTask)
{
    u8* packet = btlPacketAlloc(0x508, 0x40);
    u8* work;

    ((BtlPacket *)packet)->flags &= 0xFE;
    *(u32 *)&((BtlPacket *)packet)->updateFunc = (u32)btlPanelIsEnabled;
    work = (u8 *)((BtlPacket *)packet)->workData;
    memset(work, 0, 0x40);
    ((BtlPanel *)work)->field34 = ownerTask;
    return packet;
}


/* Synchronously acquire the panel stream archive, upload its file image, and release the directory
 * handle. */
// FUN_00202BE0
void btlPanelLoadSync(void)
{
    u8* t;

    func_00440b68(&iGpffffa578, D_00626780, 0x5FB);
    t = H_Cdvd_AcquireDirectory(D_006267D0, 0);
    H_Cdvd_ReadSync((struct HCdvd *)t);
    iGpffffb470 = TnUploadStream((u8 *)((HCdvd *)t)->fileMemory);
    H_Cdvd_Destroy((HCdvd *)t);
}
