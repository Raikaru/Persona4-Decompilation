#include "field_scene_task_api.h"
#include "mdl_matrix_translate_api.h"
#include "k_clump_look_at_api.h"
#include "kwln_task_membership_internal.h"
#include "g_data_internal.h"
#include "prim_queue_alloc_api.h"
#include "sdk_sprite_release_api.h"
#include "model_matrix_color_api.h"
#include "h_maestro_internal.h"
#include "k_view_fov_api.h"
#include "h_cdvd_directory_internal.h"
#include "h_cdvd.h"
#include "h_cdvd_lookup_internal.h"
#include "sdk_ot_append_api.h"
#include "runtime_debug_site_internal.h"
#include "snd_area_internal.h"
#include "member_access.h"
#include "operand_order_internal.h"
#include "mt_scene_internal.h"
#include "field_transition_internal.h"
/* Original translation unit k_fldLmap.c (from __FILE__ assert strings). */
#include "type.h"
#include "calendar_day_entry_internal.h"
#include "g_data_time_internal.h"
#include "sdk_sprite_loader.h"
#include "sdk_task_registration.h"
#include "include_asm.h"

typedef struct RwMatrix RwMatrix;
typedef struct RwV3d RwV3d;

extern void (*jtbl_008873EC[])(void *);
typedef struct Vec3 { f32 x; f32 y; f32 z; } Vec3;
#include "sdktask.h"
#include "primitive_queue_internal.h"
#include "resrc_manager_internal.h"
#include "rw_camera_internal.h"
#include "h_cdvd_request_internal.h"

/* Integer writes keep the retail float bit patterns, including integer zero stores. */
typedef union FldLmapCoordinate { f32 value; s32 bits; } FldLmapCoordinate;
typedef struct FldLmapPosition {
    FldLmapCoordinate x, y, z;
} FldLmapPosition;
/* Sprite/model/task handles are passed as both words and pointers by these APIs. */
typedef union FldLmapHandle { s32 value; u8 *data; void *pointer; } FldLmapHandle;

/* Layout fits inside FldLmapCreate's 0x178-byte allocation and covers every user below. */
typedef struct FldLmapWork {
    s32 state, assetsLoaded, enableToggle, selectedSlot, previousSlot, selectionDelay;
    u8 *camera;
    u8 *spriteDirectory;
    u8 *scriptDirectory;
    FldLmapHandle sprites[10];
    s32 normalSlots[5];
    s32 selectedSlots[5];
    s32 panelsVisible, togglePanels, nextPanel;
    s32 panelSlots[2];
    f32 panelOffsets[2];
    FldLmapPosition rowPosition;
    FldLmapPosition normalPositions[5];
    FldLmapPosition selectedPositions[5];
    FldLmapPosition panelPositions[2];
    FldLmapPosition marqueePosition;
    u8 pad138[8];
    FldLmapHandle slotResources[6];
    FldLmapHandle scrollTask, loadTask, scriptTask, markerTask, pathTask;
    s32 slideDirection, scrollComplete, slideDelay;
} FldLmapWork;

typedef struct FldLmapLoadWork {
    s32 state;
    u8 *directory;
    FldLmapWork *map;
} FldLmapLoadWork;

/* 0x2C bytes allocated by FldLmapScrollTaskCreate. */
typedef struct FldLmapScrollWork {
    s32 state;
    FldLmapPosition *position;
    FldLmapPosition *otherPosition;
    f32 startX, endX, direction;
    u8 pad18[4];
    s32 duration, framesLeft, delayFrames;
    s32 *completionFlag;
} FldLmapScrollWork;

/* Five saved resource positions, then direction/speed and target/selected indices. */
typedef struct FldLmapMarkerWork {
    s32 state;
    FldLmapHandle marker;
    u8 **slotResources;
    Vec3 positions[5];
    Vec3 direction;
    f32 speed;
    s32 targetSlot, selectedSlot;
} FldLmapMarkerWork;

typedef struct FldLmapPathWork {
    s32 state;
    Vec3 eye, target;
    u8 pad1C[8];
    s32 frame, duration;
    u8 pad2C[4];
    s32 targetSlot;
} FldLmapPathWork;

extern void *(*D_008873F4[])(size_t, size_t, u32);
extern void (*D_00887300[])(s32, s32);


extern void func_00440b68();
extern void sprintf(u8 *dst, u8 *src);


extern void func_003e0f40(u8 *param);
extern void fieldSceneUnload();
extern void RpSkyRenderStateSet(s32 param, s32 value);


extern s32 sdkSpriteDrawQueued(f32, f32, f32, s32, u8, s32, void *, s32, s16, s16, f32, f32, f32, void *);
extern f32 RwV3dNormalize(f32 *param, f32 *out);

#include "kwln_camera_query_internal.h"

extern f32 sinf(f32 param);
extern f32 cosf(f32 param);
extern s16 datGetDateIndex(void);
extern u8 *func_003e0f80();
extern void fieldSceneLoad(s32 fieldId, s32 roomId);
extern void fieldSceneRequestSecondaryRoom(s64 roomId);
extern s32 fieldSceneLoadStep();
extern f32 MT_Scene_GetCameraFov();
extern s32 fadeBeginReturnTransition(s32 mode, s32 duration);
extern s32 fadeStatus();
extern s32 fadeBeginTransition(s32 mode, s32 duration);
extern s32 scrStartProcedureChecked(s32 priority, s32 source, s32 size, s32 procedureIndex);
extern void func_003e9cb0(s32 frame, u8 *transform, s32 combine);

extern void FldLmapCameraMoveTo(u8 *task, s32 mode, s32 preset, f32 speed);
void FldLmapSkyState71009(void);
void FldLmapSkyState7100D(void);
extern u8 D_005F1EF8[];
extern u8 D_005F1FB8[];
extern u8 D_005F1FA8[];
extern u8 D_005F1FD0[];
extern u8 D_005F1FF0[];
extern u8 D_005F1E40[];
extern u8 D_005F1E60[];
extern u8 D_005F1E80[];
extern u8 D_005F1EA0[];
extern u8 D_005F1EC0[];
extern u8 D_005F1EE0[];
extern u8 D_005F1F10[];
extern u8 D_005F1F30[];
extern u8 D_005F1F50[];
extern u8 D_005F1F70[];
extern u8 D_005F1F90[];
extern u8 D_005F2010[];
extern u8 D_005F2030[];
extern u8 D_005F2050[];
extern u8 D_005F2070[];
extern u8 D_005F2090[];
extern s32 FldLmapScrollUpdate(u8 *task);
extern s32 FldLmapMarkerUpdate(u8 *task);
extern s32 FldLmapPathUpdate(u8 *task);
extern u8 D_005F2180[];
/* Per-slot sprite offsets and paired camera positions retain their native row strides. */
typedef struct FldLmapSlotOffsets { f32 markerX, markerY, labelX, labelY, iconX, iconY; } FldLmapSlotOffsets;
typedef struct FldLmapSelectedOffsets { f32 backgroundX, backgroundY, labelX, labelY; } FldLmapSelectedOffsets;
typedef struct FldLmapCameraPose { Vec3 eye, target; } FldLmapCameraPose;
extern f32 D_005F20B0[];
extern f32 D_005F20B4[];
extern f32 D_005F20B8[];
extern f32 D_005F20BC[];
extern f32 D_005F20C0[];
extern f32 D_005F20C4[];
extern f32 D_005F2130[];
extern f32 D_005F2134[];
extern f32 D_005F2138[];
extern f32 D_005F213C[];
extern f32 D_005F2190[];
extern f32 D_005F2194[];
extern f32 D_005F2198[];
extern f32 D_005F219C[];
extern f32 D_005F21A0[];
extern f32 D_005F21A4[];
extern f32 D_005F1E20[];
extern u16 D_008C024E[];
extern u16 D_008C0252[];
extern u8 D_00795E60[];
extern char iGpffff9f68;
extern char iGpffff9f70;
extern f32 iGpffff84a4;
extern f32 iGpffff8538;
void FldLmapDrawCornerMarks(u8 *work, u8 *position);
void FldLmapDrawSlotRow(u8 *work, u8 *position);
void FldLmapDrawSlotMarker(u8 *work, u8 *position, s32 slotIndex);
void FldLmapDrawSlotPair(u8 *work, u8 *position, s32 slotIndex);
void FldLmapDrawSlotIcon(u8 *work, u8 *position, s32 slotIndex);
void FldLmapDrawPanel(u8 *work, u8 *position, s32 slotIndex);
u8 *FldLmapMarkerTaskCreate(u8 *parent, s32 markerResource, u8 *slotResources);
void FldLmapMarkerSetTarget(u8 *task, s32 slotIndex, f32 speed);
u8 *FldLmapPathTaskCreate(u8 *parent);
void FldLmapCameraMoveTo(u8 *task, s32 mode, s32 preset, f32 speed);

extern s32 FldLmapUpdate(u8 *task);
typedef struct FldLmapMatrix {
    s32 words[16];
} FldLmapMatrix;
/* Load calendar-dependent map sprite assets; return -1 after all sprite requests complete. */
// FUN_001866D0
s32 FldLmapLoadUpdate(u8 *task)
{
    FldLmapLoadWork *loadWork;
    s32 fileSize;
    u8 directoryPath[0x4C];
    s32 timeSlot;
    s32 state;
    s32 dateIndex;
    s64 dayEntry;
    s64 dayPhase;
    u8 *work;

    work = ((SdkTask *)task)->work;

    loadWork = (FldLmapLoadWork *)work;
    state = ((FldLmapLoadWork *)work)->state;
    switch (state) {
    case 0:
        dateIndex = (s16)datGetDateIndex();
        dayEntry = (s8)calGetDayEntryByPhase(dateIndex, datGetTimeSlot());
        timeSlot = (s32)datGetTimeSlot() & 0xFF;
        if (datGetFlag(0x8A) == 1) {
            if ((s8)dayEntry == 1) {
                sprintf(directoryPath, D_005F1E40);
            } else {
                sprintf(directoryPath, D_005F1E60);
            }
        } else {
            dayPhase = (s8)dayEntry;
            if (dayPhase == 0) {
                if ((timeSlot & 0xFF) < 4) {
                    sprintf(directoryPath, D_005F1E80);
                } else {
                    sprintf(directoryPath, D_005F1EA0);
                }
            } else if (dayPhase == 2) {
                sprintf(directoryPath, D_005F1EC0);
            } else if (dayPhase == 1) {
                sprintf(directoryPath, D_005F1EE0);
            } else {
                kAssertFail(D_005F1EF8, 0xC5);
            }
        }
        func_00440b68(&iGpffff9f68, D_005F1EF8, 0xC8);
        ((FldLmapLoadWork *)work)->directory = H_Cdvd_AcquireDirectory(directoryPath, 1);
        ((FldLmapLoadWork *)work)->state = ((FldLmapLoadWork *)work)->state + 1;
        /* fallthrough */
    case 1:
        if ((s32)H_Cdvd_IsFileLoaded((struct HCdvd *)(((FldLmapLoadWork *)work)->directory)) != 0) {
            ((FldLmapWork *)((u8 *)(loadWork->map)))->sprites[5].value = (s32)sdkSpriteAdoptBlob((u32)H_Cdvd_LookupRequest((s32)D_005F1F10, &fileSize));
            ((FldLmapWork *)((u8 *)(loadWork->map)))->sprites[6].value = (s32)sdkSpriteAdoptBlob((u32)H_Cdvd_LookupRequest((s32)D_005F1F30, &fileSize));
            ((FldLmapWork *)((u8 *)(loadWork->map)))->sprites[7].value = (s32)sdkSpriteAdoptBlob((u32)H_Cdvd_LookupRequest((s32)D_005F1F50, &fileSize));
            ((FldLmapWork *)((u8 *)(loadWork->map)))->sprites[8].value = (s32)sdkSpriteAdoptBlob((u32)H_Cdvd_LookupRequest((s32)D_005F1F70, &fileSize));
            ((FldLmapWork *)((u8 *)((FldLmapLoadWork *)work)->map))->sprites[9].value = (s32)sdkSpriteAdoptBlob((u32)H_Cdvd_LookupRequest((s32)D_005F1F90, &fileSize));
            ((FldLmapLoadWork *)work)->state = ((FldLmapLoadWork *)work)->state + 1;
        }
        break;
    case 2:
        if ((hMaestroDecodeIsReady((s16 *)(((FldLmapWork *)((u8 *)(loadWork->map)))->sprites[5].value)) != 0) && (hMaestroDecodeIsReady((s16 *)(((FldLmapWork *)((u8 *)(loadWork->map)))->sprites[6].value)) != 0) && (hMaestroDecodeIsReady((s16 *)(((FldLmapWork *)((u8 *)(loadWork->map)))->sprites[7].value)) != 0) && (hMaestroDecodeIsReady((s16 *)(((FldLmapWork *)((u8 *)(loadWork->map)))->sprites[8].value)) != 0) && (hMaestroDecodeIsReady((s16 *)(((FldLmapWork *)((u8 *)((FldLmapLoadWork *)work)->map))->sprites[9].value)) != 0)) {
            ((FldLmapLoadWork *)work)->state = ((FldLmapLoadWork *)work)->state + 1;
        }
        break;
    case 3:
        return -1;
    default:
        break;
    }
    return 0;
}

/* Signal asset completion to the map task and release the directory and loader work. */
// FUN_00186A60
void FldLmapLoadDestroy(u8 *task)
{
    u8 *work;

    work = ((SdkTask *)task)->work;
    ((FldLmapWork *)((u8 *)((FldLmapLoadWork *)work)->map))->assetsLoaded = 1;
    H_Cdvd_Destroy((struct HCdvd *)(((FldLmapLoadWork *)work)->directory));
    jtbl_008873EC[0](MEMBER(void *, task, SdkTask, work));
}

/* Animate a position horizontally after a delay; optionally adjust the other panel depth and signal
 * completion. */
// FUN_00186AC0
s32 FldLmapScrollUpdate(u8 *task)
{
    FldLmapScrollWork *scrollWork;
    FldLmapPosition *otherPosition;
    s32 *completionFlag;
    s32 delayFrames;
    s32 framesLeft;
    s32 state;
    u8 *work;

    work = ((SdkTask *)task)->work;

    scrollWork = (FldLmapScrollWork *)work;
    state = ((FldLmapScrollWork *)work)->state;
    switch (state) {
    case 0:
        if (!((((FldLmapScrollWork *)work)->endX - ((FldLmapScrollWork *)work)->startX) <= 0.0f)) {
            ((FldLmapScrollWork *)work)->direction = -1.0f;
        } else {
            ((FldLmapScrollWork *)work)->direction = 1.0f;
        }
        ((FldLmapScrollWork *)work)->state = ((FldLmapScrollWork *)work)->state + 1;
    case 1:
        delayFrames = scrollWork->delayFrames;
        if (delayFrames > 0) {
            ((FldLmapScrollWork *)work)->delayFrames = delayFrames - 1;
            goto block_19;
        }
        if (((FldLmapScrollWork *)work)->direction < 0.0f) {
            scrollWork->position->x.value = (scrollWork->endX - ((FldLmapScrollWork *)work)->startX) * -sinf((iGpffff84a4 * (f32)scrollWork->framesLeft) / (f32)((FldLmapScrollWork *)work)->duration);
        } else {
            ((FldLmapScrollWork *)work)->position->x.value = (((FldLmapScrollWork *)work)->endX - ((FldLmapScrollWork *)work)->startX) * cosf((iGpffff84a4 * (f32)((FldLmapScrollWork *)work)->framesLeft) / (f32)((FldLmapScrollWork *)work)->duration);
        }
        scrollWork->position->y.value = 0.0f;
        framesLeft = scrollWork->framesLeft;
        if (framesLeft > 0) {
            ((FldLmapScrollWork *)work)->framesLeft = framesLeft - 1;
            goto block_19;
        }
        ((FldLmapScrollWork *)work)->position->x.value = ((FldLmapScrollWork *)work)->endX;
        ((FldLmapScrollWork *)work)->position->y.value = 0.0f;
        otherPosition = ((FldLmapScrollWork *)work)->otherPosition;
        if (otherPosition != NULL) {
            otherPosition->x.bits = 0xC3660000; /* -230.0f x */
        }
        completionFlag = ((FldLmapScrollWork *)work)->completionFlag;
        if (completionFlag != NULL) {
            *completionFlag = 1;
        }
        return -1;
block_19:
        ;
    default:
        return 0;
    }
}

// FUN_00186C90
void FldLmapScrollTaskDestroy(u8 *task)
{
    jtbl_008873EC[0](((SdkTask *)task)->work);
}

/* Create a delayed horizontal scroll with optional paired-position and completion outputs. */
// FUN_00186CC0
u8 *FldLmapScrollTaskCreate(u8 *parent, FldLmapPosition *position, f32 startX, f32 endX, FldLmapPosition *otherPosition, u8 *completionFlag, s32 duration, s32 delayFrames)
{
    /* Both position slots point to 12-byte positions. */
    u8 *work;
    u8 *task;
    FldLmapPosition **positionSlot;
    FldLmapPosition **otherPositionSlot;

    chkmemAllocSiteTag(D_005F1EF8, 0x175);
    work = (u8 *)D_008873F4[0](1, 0x2C, 0x40000);
    if (work == NULL) {
        return NULL;
    }
    task = (u8 *)kwlnTaskCreateChild((void *)(parent), (const void *)(D_005F1FB8), 0xF, 0, 0, FldLmapScrollUpdate, FldLmapScrollTaskDestroy, (u8 *)(work));
    positionSlot = (FldLmapPosition **)(work + MEMBER_OFFSET(FldLmapScrollWork, position));
    ((FldLmapScrollWork *)work)->position = position;
    ((FldLmapScrollWork *)work)->startX = startX;
    ((FldLmapScrollWork *)work)->endX = endX;
    otherPositionSlot = (FldLmapPosition **)(work + MEMBER_OFFSET(FldLmapScrollWork, otherPosition));
    ((FldLmapScrollWork *)work)->otherPosition = otherPosition;
    ((FldLmapScrollWork *)work)->completionFlag = (s32 *)completionFlag;
    ((FldLmapScrollWork *)work)->duration = duration;
    ((FldLmapScrollWork *)work)->framesLeft = duration;
    ((FldLmapScrollWork *)work)->delayFrames = delayFrames;
    if (otherPosition != NULL) {
        (*positionSlot)->z.bits = 0x43960000; /* 300.0f depth */
        (*otherPositionSlot)->z.bits = 0x43C80000; /* 400.0f depth */
    }
    return task;
}

/* Choose the normal or selected draw list for each of the five map slots. */
// FUN_00186E10
/* measured: retail hoists the constant 1 out of the loop instead of reloading it at both store
 * sites. */
#pragma opt_loop_invariants on
static void FldLmapSetSlotFlags(u8 *work)
{
    FldLmapWork *mapWork = (FldLmapWork *)work;
    s32 slotIndex;

    slotIndex = 0;
    while (slotIndex < 5) {
        if ((u32)*(u32 *)work > 8U) {
            ((FldLmapWork *)work)->normalSlots[slotIndex] = 0;
            ((FldLmapWork *)work)->selectedSlots[slotIndex] = 0;
        } else {
            if (mapWork->selectedSlot != slotIndex) {
                ((FldLmapWork *)work)->normalSlots[slotIndex] = 1;
            } else {
                ((FldLmapWork *)work)->normalSlots[slotIndex] = 0;
            }
            if (((FldLmapWork *)work)->selectedSlot == slotIndex) {
                ((FldLmapWork *)work)->selectedSlots[slotIndex] = 1;
            } else {
                ((FldLmapWork *)work)->selectedSlots[slotIndex] = 0;
            }
        }
        slotIndex += 1;
    }
}

#pragma push
/* measured: retail hoists the case-0 constants out of the loop, so loop-invariant optimization
 * stays on here. Drive map loading, slot input, panel transitions, camera tasks, and exit-script
 * dispatch. */
// FUN_00186EB0
s32 FldLmapUpdate(u8 *task)
{
    FldLmapWork *mapWork;
    u8 *parent;
    u8 *work;
    s32 slotIndex;
    u8 markerPosition[12];
    s32 fileSize;
    extern s32 sdkSndStartStream(s16 index, s16 stream, s16 value, s16 flags);

    parent = task;
    work = ((SdkTask *)task)->work;
    mapWork = (FldLmapWork *)work;
    if (*(u32 *)work > 4U) {
        {
            u8 *cursor;
            u32 bytesLeft;
            cursor = markerPosition;
            bytesLeft = 12;
            if (cursor != 0) {
                do {
                    *cursor++ = 0;
                    bytesLeft--;
                } while (bytesLeft != 0);
            }
        }
        FldLmapSetSlotFlags(work);
        mapWork->rowPosition.z.value = 700.0f;
        FldLmapDrawCornerMarks(work, work + MEMBER_OFFSET(FldLmapWork, rowPosition));
        ((Vec3 *)markerPosition)->z = (f32)590;
        for (slotIndex = 0; slotIndex < 5; slotIndex++) {
            if (((FldLmapWork *)work)->normalSlots[slotIndex] != 0) {
                FldLmapDrawSlotMarker(work, markerPosition, slotIndex);
                FldLmapDrawSlotPair(work, work + slotIndex * 12 + MEMBER_OFFSET(FldLmapWork, normalPositions), slotIndex);
            }
        }
        for (slotIndex = 0; slotIndex < 5; slotIndex++) {
            if (((FldLmapWork *)work)->selectedSlots[slotIndex] != 0) {
                FldLmapDrawSlotIcon(work, work + slotIndex * 12 + MEMBER_OFFSET(FldLmapWork, selectedPositions), slotIndex);
            }
        }
        ((FldLmapWork *)work)->rowPosition.z.value = 500.0f;
        FldLmapDrawSlotRow(work, work + MEMBER_OFFSET(FldLmapWork, rowPosition));
        if ((((FldLmapWork *)work)->assetsLoaded != 0) && (((FldLmapWork *)work)->panelsVisible != 0)) {
            if (((FldLmapWork *)work)->panelPositions[0].z.value >= ((FldLmapWork *)work)->panelPositions[1].z.value) {
                FldLmapDrawPanel(work, work + MEMBER_OFFSET(FldLmapWork, panelPositions[0]), ((FldLmapWork *)work)->panelSlots[0]);
                FldLmapDrawPanel(work, work + MEMBER_OFFSET(FldLmapWork, panelPositions[1]), ((FldLmapWork *)work)->panelSlots[1]);
            } else {
                FldLmapDrawPanel(work, work + MEMBER_OFFSET(FldLmapWork, panelPositions[1]), ((FldLmapWork *)work)->panelSlots[1]);
                FldLmapDrawPanel(work, work + MEMBER_OFFSET(FldLmapWork, panelPositions[0]), ((FldLmapWork *)work)->panelSlots[0]);
            }
        }
    }
    switch (((FldLmapWork *)work)->state) {
    case 0: {
        s32 slotIndex;
        f32 iconStartX = (f32)-427;
        f32 iconDepth = (f32)550;
        s32 pairStartXBits = 0xC3BB0000;
        s32 pairDepthBits = 0x44160000;
        for (slotIndex = 0; slotIndex < 5; slotIndex++) {
            ((FldLmapWork *)work)->normalPositions[slotIndex].x.bits = pairStartXBits;
            ((FldLmapWork *)work)->normalPositions[slotIndex].y.bits = 0;
            ((FldLmapWork *)work)->normalPositions[slotIndex].z.bits = pairDepthBits;
            ((FldLmapWork *)work)->selectedPositions[slotIndex].x.value = iconStartX;
            ((FldLmapWork *)work)->selectedPositions[slotIndex].y.bits = 0;
            ((FldLmapWork *)work)->selectedPositions[slotIndex].z.value = iconDepth;
        }
        ((FldLmapWork *)work)->panelsVisible = 1;
        ((FldLmapWork *)work)->panelOffsets[0] = -330.0f;
        ((FldLmapWork *)work)->panelOffsets[1] = -330.0f;
        ((FldLmapWork *)work)->panelPositions[0].x.value = -230.0f;
        ((FldLmapWork *)work)->panelPositions[0].y.bits = 0;
        ((FldLmapWork *)work)->panelPositions[0].z.value = 400.0f;
        ((FldLmapWork *)work)->panelPositions[1].x.value = -230.0f;
        ((FldLmapWork *)work)->panelPositions[1].y.bits = 0;
        ((FldLmapWork *)work)->panelPositions[1].z.value = 400.0f;
        ((FldLmapWork *)work)->marqueePosition.x.value = 36.0f;
        ((FldLmapWork *)work)->marqueePosition.y.bits = 0;
        ((FldLmapWork *)work)->marqueePosition.z.value = 200.0f;
        ((FldLmapWork *)work)->togglePanels = 1;
        ((FldLmapWork *)work)->state = ((FldLmapWork *)work)->state + 1;
    }
    /* fallthrough */
    case 1:
        ((FldLmapWork *)work)->camera = func_003e0f80();
        fieldSceneLoad(1, 1);
        fieldSceneRequestSecondaryRoom((s16)FldEnvStateFromCalendar(1, 1));
        func_00440b68(&iGpffff9f68, D_005F1EF8, 0x211);
        ((FldLmapWork *)work)->spriteDirectory = H_Cdvd_AcquireDirectory(D_005F1FD0, 1);
        func_00440b68(&iGpffff9f68, D_005F1EF8, 0x212);
        ((FldLmapWork *)work)->scriptDirectory = H_Cdvd_AcquireDirectory(D_005F1FF0, 0);
        ((FldLmapWork *)work)->state = ((FldLmapWork *)work)->state + 1;
    /* fallthrough */
    case 2: {
        if (fieldSceneLoadStep() == 0) {
            break;
        }
        if ((s32)H_Cdvd_IsFileLoaded((struct HCdvd *)(((FldLmapWork *)work)->spriteDirectory)) == 0) {
            break;
        }
        if ((s32)H_Cdvd_IsFileLoaded((struct HCdvd *)(((FldLmapWork *)work)->scriptDirectory)) == 0) {
            break;
        }
        *(FldLmapMatrix *)mapWork->camera = *(FldLmapMatrix *)MT_Scene_GetCameraResFirst();
        {
            u8 *camera = (u8 *)kwlnGetCamera();
            K_View_SetFov((struct RwCamera *)camera, MT_Scene_GetCameraFov());
        }
        {
            u8 *camera = (u8 *)kwlnGetCamera();
            func_003e9cb0((s32)((RwObject *)camera)->parent, ((FldLmapWork *)work)->camera, 0);
        }
        ((FldLmapWork *)work)->sprites[0].value = (s32)sdkSpriteAdoptBlob((u32)H_Cdvd_LookupRequest((s32)D_005F2010, &fileSize));
        ((FldLmapWork *)work)->sprites[2].value = (s32)sdkSpriteAdoptBlob((u32)H_Cdvd_LookupRequest((s32)D_005F2030, &fileSize));
        ((FldLmapWork *)work)->sprites[3].value = (s32)sdkSpriteAdoptBlob((u32)H_Cdvd_LookupRequest((s32)D_005F2050, &fileSize));
        ((FldLmapWork *)work)->sprites[1].value = (s32)sdkSpriteAdoptBlob((u32)H_Cdvd_LookupRequest((s32)D_005F2070, &fileSize));
        ((FldLmapWork *)work)->sprites[4].value = (s32)sdkSpriteAdoptBlob((u32)H_Cdvd_LookupRequest((s32)D_005F2090, &fileSize));
        ((FldLmapWork *)work)->scriptTask.data = (u8 *)scrStartProcedureChecked(15, MEMBER(s32, ((FldLmapWork *)work)->scriptDirectory, HCdvdRequest, data), ((HCdvdRequest *)((FldLmapWork *)work)->scriptDirectory)->signedSize, 0);
        ((FldLmapWork *)work)->state = ((FldLmapWork *)work)->state + 1;
    }
    /* fallthrough */
    case 3:
        if (hMaestroDecodeIsReady((s16 *)(((FldLmapWork *)work)->sprites[0].value)) == 0) {
            break;
        }
        if (hMaestroDecodeIsReady((s16 *)(((FldLmapWork *)work)->sprites[2].value)) == 0) {
            break;
        }
        if (hMaestroDecodeIsReady((s16 *)(((FldLmapWork *)work)->sprites[3].value)) == 0) {
            break;
        }
        if (hMaestroDecodeIsReady((s16 *)(((FldLmapWork *)work)->sprites[1].value)) == 0) {
            break;
        }
        if (hMaestroDecodeIsReady((s16 *)(((FldLmapWork *)work)->sprites[4].value)) == 0) {
            break;
        }
        if (kwlnTaskIsLinked((void *)((FldLmapWork *)work)->scriptTask.data) == 1) {
            break;
        }
        H_Cdvd_Destroy((struct HCdvd *)(mapWork->spriteDirectory));
        ((FldLmapWork *)work)->spriteDirectory = NULL;
        ((FldLmapWork *)work)->assetsLoaded = 0;
        chkmemAllocSiteTag(D_005F1EF8, 0x104);
        {
            u8 *loadWork = (u8 *)D_008873F4[0](1, 12, 0x40000);
            s32 loadTask;
            if (loadWork == NULL) {
                loadTask = 0;
            } else {
                loadTask = (s32)kwlnTaskCreateChild((void *)(parent), (const void *)(D_005F1FA8), 15, 0, 0, FldLmapLoadUpdate, FldLmapLoadDestroy, (u8 *)(loadWork));
                ((FldLmapLoadWork *)loadWork)->map = (FldLmapWork *)work;
            }
            ((FldLmapWork *)work)->loadTask.value = loadTask;
        }
        mapWork->slotResources[0].value = (s32)MT_Scene_GetRes(0x280A);
        ((FldLmapWork *)work)->slotResources[1].value = (s32)MT_Scene_GetRes(0x2809);
        ((FldLmapWork *)work)->slotResources[2].value = (s32)MT_Scene_GetRes(0x2806);
        ((FldLmapWork *)work)->slotResources[3].value = (s32)MT_Scene_GetRes(0x2808);
        ((FldLmapWork *)work)->slotResources[4].value = (s32)MT_Scene_GetRes(0x2807);
        ((FldLmapWork *)work)->slotResources[5].value = (s32)MT_Scene_GetRes(0x2805);
        mapWork->markerTask.data = FldLmapMarkerTaskCreate(parent, ((FldLmapWork *)work)->slotResources[0].value, work + MEMBER_OFFSET(FldLmapWork, slotResources[1]));
        FldLmapMarkerSetTarget(((FldLmapWork *)work)->markerTask.data, ((FldLmapWork *)work)->selectedSlot, 0.0f);
        mapWork->pathTask.data = FldLmapPathTaskCreate(parent);
        FldLmapCameraMoveTo(((FldLmapWork *)work)->pathTask.data, mapWork->selectedSlot, mapWork->selectedSlot, 0.0f);
        if (sndRequestAreaTrack() == 0) {
            sndPlayAreaCue();
        }
        fadeBeginReturnTransition(1, 0);
        ((FldLmapWork *)work)->state = ((FldLmapWork *)work)->state + 1;
    /* fallthrough */
    case 4:
        if (fadeStatus() == 0) {
            break;
        }
        ((FldLmapWork *)work)->scrollTask.data = FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, rowPosition)), -230.0f, 0.0f, NULL, NULL, 10, 0);
        ((FldLmapWork *)work)->state = ((FldLmapWork *)work)->state + 1;
    /* fallthrough */
    case 5:
        if (kwlnTaskIsLinked((void *)mapWork->scrollTask.data) == 1) {
            break;
        }
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, normalPositions[0])), -200.0f, 0.0f, NULL, NULL, 8, 0);
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, normalPositions[1])), -200.0f, 0.0f, NULL, NULL, 8, 2);
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, normalPositions[2])), -200.0f, 0.0f, NULL, NULL, 8, 4);
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, normalPositions[3])), -200.0f, 0.0f, NULL, NULL, 8, 6);
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, normalPositions[4])), -200.0f, 0.0f, NULL, NULL, 8, 8);
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, selectedPositions[0])), -200.0f, 0.0f, NULL, NULL, 8, 0);
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, selectedPositions[1])), -200.0f, 0.0f, NULL, NULL, 8, 2);
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, selectedPositions[2])), -200.0f, 0.0f, NULL, NULL, 8, 4);
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, selectedPositions[3])), -200.0f, 0.0f, NULL, NULL, 8, 6);
        ((FldLmapWork *)work)->scrollTask.data = FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, selectedPositions[4])), -200.0f, 0.0f, NULL, NULL, 8, 8);
        ((FldLmapWork *)work)->state = ((FldLmapWork *)work)->state + 1;
    /* fallthrough */
    case 6:
        if (kwlnTaskIsLinked((void *)((FldLmapWork *)work)->scrollTask.data) == 1) {
            break;
        }
        ((FldLmapWork *)work)->state = ((FldLmapWork *)work)->state + 1;
    /* fallthrough */
    case 7:
        if (((FldLmapWork *)work)->enableToggle == 1) {
            if (((D_008C024E[0] & 4) != 0) || ((D_008C024E[0] & 1) != 0) || ((D_008C024E[0] & 8) != 0) || ((D_008C024E[0] & 2) != 0)) {
                ((FldLmapWork *)work)->panelsVisible = !(((FldLmapWork *)work)->togglePanels);
                ((FldLmapWork *)work)->togglePanels = !(((FldLmapWork *)work)->togglePanels);
            }
        }
        if ((D_008C024E[0] & 0x40) != 0) {
            s32 slotIndex;
            for (slotIndex = 0; slotIndex < 5; slotIndex++) {
                if (((FldLmapWork *)work)->selectedSlot == slotIndex) {
                    FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + slotIndex * 12 + MEMBER_OFFSET(FldLmapWork, selectedPositions)), 0.0f, -300.0f, NULL, NULL, 10, 6);
                } else {
                    ((FldLmapWork *)work)->scrollTask.data = FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + slotIndex * 12 + MEMBER_OFFSET(FldLmapWork, normalPositions)), 0.0f, -230.0f, NULL, NULL, 10, 0);
                }
            }
            ((FldLmapWork *)work)->togglePanels = 0;
            ((FldLmapWork *)work)->state = 8;
            sdkSndStartStream(0, 0, 0, 1);
            break;
        } else {
            if ((D_008C0252[0] & 0x1000) != 0) {
                sdkSndStartStream(0, 0, 0, 0);
                ((FldLmapWork *)work)->selectedSlot = ((FldLmapWork *)work)->selectedSlot - 1;
                ((FldLmapWork *)work)->selectionDelay = 0;
            } else if ((D_008C0252[0] & 0x4000) != 0) {
                sdkSndStartStream(0, 0, 0, 0);
                ((FldLmapWork *)work)->selectedSlot = ((FldLmapWork *)work)->selectedSlot + 1;
                ((FldLmapWork *)work)->selectionDelay = 0;
            }
            if (mapWork->selectedSlot < 0) {
                ((FldLmapWork *)work)->selectedSlot = 4;
            }
            if (mapWork->selectedSlot > 4) {
                ((FldLmapWork *)work)->selectedSlot = 0;
            }
            if (mapWork->previousSlot != mapWork->selectedSlot) {
                ((FldLmapWork *)work)->selectionDelay = ((FldLmapWork *)work)->selectionDelay + 1;
            }
            FldLmapMarkerSetTarget(((FldLmapWork *)work)->markerTask.data, mapWork->selectedSlot, 0.0f);
            if (mapWork->selectionDelay > 5) {
                ((s32 *)(work + MEMBER_OFFSET(FldLmapWork, panelSlots)))[mapWork->nextPanel] = mapWork->selectedSlot;
                {
                    s32 panelIndex = mapWork->nextPanel;
                    s32 otherPanel = !panelIndex;
                    FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + panelIndex * 12 + MEMBER_OFFSET(FldLmapWork, panelPositions)), -230.0f, 0.0f, (FldLmapPosition *)(work + otherPanel * 12 + MEMBER_OFFSET(FldLmapWork, panelPositions)), work + MEMBER_OFFSET(FldLmapWork, scrollComplete), 8, 0);
                }
                ((f32 *)(work + MEMBER_OFFSET(FldLmapWork, panelOffsets)))[((FldLmapWork *)work)->nextPanel] = -330.0f;
                ((FldLmapWork *)work)->nextPanel = !(((FldLmapWork *)work)->nextPanel);
                FldLmapCameraMoveTo(((FldLmapWork *)work)->pathTask.data, mapWork->previousSlot, mapWork->selectedSlot, 3.0f);
                ((FldLmapWork *)work)->previousSlot = ((FldLmapWork *)work)->selectedSlot;
                ((FldLmapWork *)work)->selectionDelay = 0;
                ((FldLmapWork *)work)->marqueePosition.x.value = 0.0f;
            }
            if (mapWork->slideDirection == 0) {
                s32 panelOffset = !(mapWork->nextPanel) * 4;
                u8 *panelCursor = (u8 *)(panelOffset + (s32)work);

                if (((FldLmapWork *)panelCursor)->panelOffsets[0] < 0.0f) {
                    if (mapWork->slideDelay == 0) {
                        MEMBER(f32, panelCursor, FldLmapWork, panelOffsets[0]) = MEMBER(f32, panelCursor, FldLmapWork, panelOffsets[0]) + 1.0f;
                    }
                } else {
                    ((FldLmapWork *)work)->slideDelay = 90;
                    ((FldLmapWork *)work)->slideDirection = 1;
                }
            } else {
                s32 panelOffset = !(((FldLmapWork *)work)->nextPanel) * 4;
                u8 *panelCursor = (u8 *)(panelOffset + (s32)work);

                if (((FldLmapWork *)panelCursor)->panelOffsets[0] > -330.0f) {
                    if (((FldLmapWork *)work)->slideDelay == 0) {
                        ((FldLmapWork *)work)->panelOffsets[!((FldLmapWork *)work)->nextPanel] = ((FldLmapWork *)work)->panelOffsets[!((FldLmapWork *)work)->nextPanel] - 1.0f;
                    }
                } else {
                    ((FldLmapWork *)work)->slideDelay = 90;
                    ((FldLmapWork *)work)->slideDirection = 0;
                }
            }
            if (mapWork->slideDelay > 0) {
                ((FldLmapWork *)work)->slideDelay = ((FldLmapWork *)work)->slideDelay - 1;
            }
            if (mapWork->scrollComplete != 0) {
                ((FldLmapWork *)work)->slideDirection = 0;
                ((FldLmapWork *)work)->scrollComplete = 0;
                ((FldLmapWork *)work)->slideDelay = 0;
            }
            mapWork->marqueePosition.x.value = mapWork->marqueePosition.x.value - 2.0f;
            {
                s32 visiblePanel = !(((FldLmapWork *)work)->nextPanel);
                s32 panelSlot = ((s32 *)(work + MEMBER_OFFSET(FldLmapWork, panelSlots)))[visiblePanel];
                if (mapWork->marqueePosition.x.value < D_005F1E20[panelSlot]) {
                    ((FldLmapWork *)work)->marqueePosition.x.value = 36.0f;
                }
            }
        }
        break;
    case 8:
        if (kwlnTaskIsLinked((void *)((FldLmapWork *)work)->scrollTask.data) == 1) {
            break;
        }
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, rowPosition)), 0.0f, -230.0f, NULL, NULL, 10, 0);
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, panelPositions[0])), 0.0f, -230.0f, NULL, NULL, 10, 0);
        FldLmapScrollTaskCreate(parent, (FldLmapPosition *)(work + MEMBER_OFFSET(FldLmapWork, panelPositions[1])), 0.0f, -230.0f, NULL, NULL, 10, 0);
        fadeBeginTransition(1, 0);
        ((FldLmapWork *)work)->state = ((FldLmapWork *)work)->state + 1;
        break;
    case 9:
        if (fadeStatus() == 0) {
            break;
        }
        if (((FldLmapWork *)work)->assetsLoaded == 0) {
            break;
        }
        if (((FldLmapWork *)work)->enableToggle == 0) {
            scrStartProcedureChecked(15, MEMBER(s32, ((FldLmapWork *)work)->scriptDirectory, HCdvdRequest, data), ((HCdvdRequest *)((FldLmapWork *)work)->scriptDirectory)->signedSize, ((FldLmapWork *)work)->selectedSlot + 1);
        }
        ((FldLmapWork *)work)->state = ((FldLmapWork *)work)->state + 1;
        break;
    case 10:
        break;
    default:
        break;
    }
    return 0;
}

#pragma pop
/* Release map sprites, scene resources, saved camera, and task work. */
// FUN_00187DA0
void FldLmapDestroy(u8 *task)
{
    u8 *work;

    work = ((SdkTask *)task)->work;
    sdkSpriteRelease(((FldLmapWork *)work)->sprites[0].data);
    sdkSpriteRelease(((FldLmapWork *)work)->sprites[2].data);
    sdkSpriteRelease(((FldLmapWork *)work)->sprites[3].data);
    sdkSpriteRelease(((FldLmapWork *)work)->sprites[1].data);
    sdkSpriteRelease(((FldLmapWork *)work)->sprites[4].data);
    sdkSpriteRelease(((FldLmapWork *)work)->sprites[5].data);
    sdkSpriteRelease(((FldLmapWork *)work)->sprites[6].data);
    sdkSpriteRelease(((FldLmapWork *)work)->sprites[7].data);
    sdkSpriteRelease(((FldLmapWork *)work)->sprites[8].data);
    sdkSpriteRelease(((FldLmapWork *)work)->sprites[9].data);
    fieldSceneUnload();
    func_003e0f40(((FldLmapWork *)work)->camera);
    H_Cdvd_Destroy((struct HCdvd *)(((FldLmapWork *)work)->scriptDirectory));
    jtbl_008873EC[0](MEMBER(void *, task, SdkTask, work));
}

/* Create the map task with an initial slot and optional panel-toggle input. */
// FUN_00187E80
u8 *FldLmapCreate(u8 *parent, s32 selectedSlot, s32 enableToggle)
{
    u8 *work;
    u8 *task;

    chkmemAllocSiteTag(D_005F1EF8, 0x343);
    work = (u8 *)D_008873F4[0](1, 0x178, 0x40000);
    if (work == NULL) {
        return NULL;
    }
    task = (u8 *)kwlnTaskCreateChild((void *)(parent), (const void *)(&iGpffff9f70), 0xF, 0, 0, FldLmapUpdate, FldLmapDestroy, (u8 *)(work));
    ((FldLmapWork *)work)->selectedSlot = selectedSlot;
    ((FldLmapWork *)work)->previousSlot = -1;
    ((FldLmapWork *)work)->enableToggle = enableToggle;
    return task;
}

/* Install the shared map sprite render state and the 0x71009 SKY state. */
// FUN_00187F50
void FldLmapSkyState71009(void)
{
    void (**tbl)(s32, s32);

    tbl = (void (**)(s32, s32))(u32)D_00887300;
    tbl[0](6, 1);
    tbl[0](8, 1);
    tbl[0](0xC, 1);
    tbl[0](7, 2);
    tbl[0](9, 2);
    tbl[0](2, 4);
    tbl[0](0xE, 0);
    RpSkyRenderStateSet(2, 0x44);
    RpSkyRenderStateSet(3, 0x71009);
}

/* Install the shared map sprite render state and the 0x7100D SKY state. */
// FUN_00188030
void FldLmapSkyState7100D(void)
{
    void (**tbl)(s32, s32);

    tbl = (void (**)(s32, s32))(u32)D_00887300;
    tbl[0](6, 1);
    tbl[0](8, 1);
    tbl[0](0xC, 1);
    tbl[0](7, 2);
    tbl[0](9, 2);
    tbl[0](2, 4);
    tbl[0](0xE, 0);
    RpSkyRenderStateSet(2, 0x44);
    RpSkyRenderStateSet(3, 0x7100D);
}

/* Install the panel mask render state and the 0x72001 SKY state. */
// FUN_00188110
void FldLmapSkyState72001(void)
{
    void (**tbl)(s32, s32);

    tbl = (void (**)(s32, s32))(u32)D_00887300;
    tbl[0](6, 1);
    tbl[0](8, 1);
    tbl[0](0xC, 1);
    tbl[0](7, 2);
    tbl[0](9, 2);
    tbl[0](2, 4);
    tbl[0](0xE, 0);
    tbl[0](1, 0);
    RpSkyRenderStateSet(2, 0x44);
    RpSkyRenderStateSet(3, 0x72001);
}

/* Draw the two corner marks relative to the supplied screen position. */
// FUN_00188200
void FldLmapDrawCornerMarks(u8 *work, u8 *position)
{
    const FldLmapPosition *screenPosition = (const FldLmapPosition *)position;
    f32 x;
    f32 y;

    x = -32.0f;
    x += ((const FldLmapPosition *)position)->x.value;
    y = -7.0f + screenPosition->y.value;
    sdkSpriteDrawQueued((f32)(s32)x, (f32)(s32)y, screenPosition->z.value, 0xFFFFFF, 0xFF, 0, MEMBER(void *, work, FldLmapWork, sprites[0].pointer), 1, 0, 0, 0.0f, 1.0f, 1.0f, D_00795E60);
    x = -32.0f;
    x += ((const FldLmapPosition *)position)->x.value;
    y = 224.0f + ((const FldLmapPosition *)position)->y.value;
    sdkSpriteDrawQueued((f32)(s32)x, (f32)(s32)y, ((const FldLmapPosition *)position)->z.value, 0xFFFFFF, 0xFF, 1, ((FldLmapWork *)work)->sprites[0].pointer, 1, 0, 0, 0.0f, 1.0f, 1.0f, D_00795E60);
}

/* Queue the row render state and draw the five two-column slot backgrounds; the column offset is
 * added before the caller's x coordinate. */
// FUN_00188320
void FldLmapDrawSlotRow(u8 *work, u8 *position)
{
    FldLmapWork *mapWork = (FldLmapWork *)work;
    Vec3 *screenPosition = (Vec3 *)position;
    s32 rowIndex;
    s32 columnIndex;
    u8 *queueNode;
    f32 x;
    f32 y;
    f32 rowOffset;
    const f32 *coordinates;

    coordinates = (const f32 *)position;
    queueNode = PrimAllocQueueNode();
    ((PrimQueueNode *)queueNode)->callback = FldLmapSkyState71009;
    ((PrimQueueNode *)queueNode)->argument.handle = 0;
    PrimAppendNode(D_00795E60, queueNode);
    x = -44.0f;
    x += ((Vec3 *)position)->x;
    y = -7.0f + screenPosition->y;
    sdkSpriteDrawQueued(
        (f32)(s32)x,
        (f32)(s32)y,
        screenPosition->z - 10.0f,
        0x313131,
        0xFF,
        0,
        mapWork->sprites[2].pointer,
        0,
        0,
        0,
        0.0f,
        1.0f,
        1.0f,
        D_00795E60);
    x = -44.0f;
    x += ((Vec3 *)position)->x;
    y = 224.0f + screenPosition->y;
    sdkSpriteDrawQueued(
        (f32)(s32)x,
        (f32)(s32)y,
        screenPosition->z - 10.0f,
        0x313131,
        0xFF,
        1,
        mapWork->sprites[2].pointer,
        0,
        0,
        0,
        0.0f,
        1.0f,
        1.0f,
        D_00795E60);
    rowIndex = 0;
    while (rowIndex < 5) {
        columnIndex = 0;
        rowOffset = 102.0f * (f32)rowIndex;
        while (columnIndex < 2) {
            x = 93.0f * (f32)columnIndex + (-5.0f + coordinates[0]);
            y = -40.0f + ((Vec3 *)position)->y + rowOffset;
            sdkSpriteDrawQueued(
                (f32)(s32)x,
                (f32)(s32)y,
                ((Vec3 *)position)->z,
                0x393939,
                0xFF,
                3,
                ((FldLmapWork *)work)->sprites[2].pointer,
                1,
                0,
                0,
                0.0f,
                1.0f,
                1.0f,
                D_00795E60);
            columnIndex += 1;
        }
        rowIndex += 1;
    }
}

/* Draw one slot marker using the interleaved per-slot position table. */
// FUN_00188590
void FldLmapDrawSlotMarker(u8 *work, u8 *position, s32 slotIndex)
{
    f32 *slotMarkerYColumn;
    f32 *slotMarkerXColumn;
    s32 tableOffset;
    u8 *queueNode;
    f32 depth;
    queueNode = PrimAllocQueueNode();
    ((PrimQueueNode *)queueNode)->callback = (void (*)(void))FldLmapSkyState7100D;
    ((PrimQueueNode *)queueNode)->argument.handle = 0;
    PrimAppendNode(D_00795E60, queueNode);
    tableOffset = slotIndex * (s32)sizeof(FldLmapSlotOffsets);
    slotMarkerYColumn = (f32 *)((u8 *)D_005F20B4 + tableOffset);
    slotMarkerXColumn = (f32 *)((u8 *)D_005F20B0 + tableOffset);
    depth = ((Vec3 *)position)->z;
    sdkSpriteDrawQueued((f32)(s32)(((Vec3 *)position)->x + *slotMarkerXColumn), (f32)(s32)(((Vec3 *)position)->y + *slotMarkerYColumn), depth, 0xFF0000, 2, slotIndex, ((FldLmapWork *)work)->sprites[4].pointer, 0, 0, 0, 0.0f, 1.0f, 1.0f, D_00795E60);
}

/* Draw a slot's label sprite and its icon sprite, each placed at the slot's table offsets from the
 * given screen position. */
// FUN_00188690
void FldLmapDrawSlotPair(u8 *work, u8 *position, s32 slotIndex)
{
    f32 *slotIconYColumn;
    f32 *slotIconXColumn;
    f32 *slotLabelYColumn;
    f32 *slotLabelXColumn;
    const FldLmapPosition *screenPosition = (const FldLmapPosition *)position;
    s32 tableOffset;
    f32 y;
    f32 x;

    tableOffset = slotIndex * (s32)sizeof(FldLmapSlotOffsets);

    slotIconYColumn = (f32 *)((u8 *)D_005F20C4 + tableOffset);

    slotIconXColumn = (f32 *)((u8 *)D_005F20C0 + tableOffset);

    slotLabelYColumn = (f32 *)((u8 *)D_005F20BC + tableOffset);

    slotLabelXColumn = (f32 *)((u8 *)D_005F20B8 + tableOffset);
    x = ((const FldLmapPosition *)position)->x.value + *slotLabelXColumn;
    y = screenPosition->y.value + *slotLabelYColumn;
    sdkSpriteDrawQueued((f32)(s32)x, (f32)(s32)y, screenPosition->z.value, 0xFFFF81, 0xFF, 7, ((FldLmapWork *)work)->sprites[4].pointer, 1, 0, 0, 0.0f, 1.0f, 1.0f, D_00795E60);
    x = ((const FldLmapPosition *)position)->x.value + *slotIconXColumn;
    y = ((const FldLmapPosition *)position)->y.value + *slotIconYColumn;
    sdkSpriteDrawQueued((f32)(s32)x, (f32)(s32)y, ((const FldLmapPosition *)position)->z.value, 0xEC7C00, 0xFF, slotIndex + 7, ((FldLmapWork *)work)->sprites[1].pointer, 1, 0, 0, 0.0f, 1.0f, 1.0f, D_00795E60);
}

/* Draw the selected slot background and label. */
// FUN_001887F0
void FldLmapDrawSlotIcon(u8 *work, u8 *position, s32 slotIndex)
{
    f32 *slotLabelYColumn;
    f32 *slotLabelXColumn;
    f32 *slotBackgroundYColumn;
    f32 *slotBackgroundXColumn;
    const FldLmapPosition *screenPosition = (const FldLmapPosition *)position;
    s32 tableOffset;
    f32 y;
    f32 x;

    tableOffset = slotIndex * (s32)sizeof(FldLmapSelectedOffsets);

    slotLabelYColumn = (f32 *)((u8 *)D_005F213C + tableOffset);

    slotLabelXColumn = (f32 *)((u8 *)D_005F2138 + tableOffset);

    slotBackgroundYColumn = (f32 *)((u8 *)D_005F2134 + tableOffset);

    slotBackgroundXColumn = (f32 *)((u8 *)D_005F2130 + tableOffset);
    x = ((const FldLmapPosition *)position)->x.value + *slotBackgroundXColumn;
    y = screenPosition->y.value + *slotBackgroundYColumn;
    sdkSpriteDrawQueued((f32)(s32)x, (f32)(s32)y, screenPosition->z.value, 0x313131, 0xFF, 6, ((FldLmapWork *)work)->sprites[4].pointer, 1, 0, 0, 0.0f, 1.0f, 1.0f, D_00795E60);
    x = ((const FldLmapPosition *)position)->x.value + *slotLabelXColumn;
    y = ((const FldLmapPosition *)position)->y.value + *slotLabelYColumn;
    sdkSpriteDrawQueued((f32)(s32)x, (f32)(s32)y, ((const FldLmapPosition *)position)->z.value, 0xFFFFFF, 0xFF, slotIndex + 7, ((FldLmapWork *)work)->sprites[1].pointer, 1, 0, 0, 0.0f, 1.0f, 1.0f, D_00795E60);
}

/* Draw a clipped content panel using its independently scrolling horizontal offset. */
// FUN_00188940
void FldLmapDrawPanel(u8 *work, u8 *position, s32 slotIndex)
{
    const FldLmapPosition *screenPosition = (const FldLmapPosition *)position;
    f32 x;
    f32 contentX;
    f32 y;
    u8 *cursor;
    u8 *queueNode;
    s32 offset;

    cursor = PrimAllocQueueNode();
    ((PrimQueueNode *)cursor)->callback = (void (*)(void))FldLmapSkyState71009;
    ((PrimQueueNode *)cursor)->argument.handle = 0;
    PrimAppendNode(D_00795E60, cursor);
    x = -45.0f;
    x += ((const FldLmapPosition *)position)->x.value;
    y = -5.0f + screenPosition->y.value;
    sdkSpriteDrawQueued((f32)(s32)x, (f32)(s32)y, screenPosition->z.value - 10.0f, 0xFF0000, 0xFF, 0, MEMBER(void *, work, FldLmapWork, sprites[2].pointer), 0, 0, 0, 0.0f, 1.0f, 1.0f, D_00795E60);
    x = -45.0f;
    x += ((const FldLmapPosition *)position)->x.value;
    y = 224.0f + screenPosition->y.value;
    sdkSpriteDrawQueued((f32)(s32)x, (f32)(s32)y, screenPosition->z.value - 10.0f, 0xFF0000, 0xFF, 1, ((FldLmapWork *)work)->sprites[2].pointer, 0, 0, 0, 0.0f, 1.0f, 1.0f, D_00795E60);
    queueNode = PrimAllocQueueNode();
    ((PrimQueueNode *)queueNode)->callback = (void (*)(void))FldLmapSkyState72001;
    ((PrimQueueNode *)queueNode)->argument.handle = 0;
    PrimAppendNode(D_00795E60, queueNode);
    x = 185.0f;
    x += ((const FldLmapPosition *)position)->x.value;
    y = 0.0f;
    sdkSpriteDrawQueued((f32)(s32)x, (f32)(s32)y, screenPosition->z.value - 10.0f, 0xFFFFFF, 0, 7, ((FldLmapWork *)work)->sprites[3].pointer, 0, 0, 0, 0, iGpffff8538, 1.0f, D_00795E60);
    offset = (slotIndex ^ ((FldLmapWork *)work)->panelSlots[0]) != 0;
    offset *= 4;
    cursor = (u8 *)(offset + (s32)work);
    y = ((FldLmapWork *)cursor)->panelOffsets[0];
    contentX = ((const FldLmapPosition *)position)->x.value - 1.0f;
    contentX += y;
    y = ((const FldLmapPosition *)position)->y.value;
    y -= 1.0f;
    offset = slotIndex * 4;
    cursor = (u8 *)(offset + (s32)work);
    sdkSpriteDrawQueued((f32)(s32)contentX, (f32)(s32)y, ((const FldLmapPosition *)position)->z.value, 0xFFFFFF, 0xFF, 0, ((FldLmapWork *)cursor)->sprites[5].pointer, 1, 0, 0, 0.0f, 1.0f, 1.0f, D_00795E60);
}

/* Show the selected scene resource and move the map marker toward its target position. */
// FUN_00188BE0
/* measured: retail hoists the loop-invariant ~2 mask out of the loop, which needs
 * opt_loop_invariants enabled. */
s32 FldLmapMarkerUpdate(u8 *task)
{
    FldLmapMarkerWork *markerWork;
    Vec3 direction;
    Vec3 position;
    f32 coordinate;
    s32 targetOffset;
    s32 state;
    s32 slotIndex;
    u8 *work;
    u8 *cursor;
    u8 *otherResource;
    u8 *selectedResource;

    work = ((SdkTask *)task)->work;

    markerWork = (FldLmapMarkerWork *)work;
    slotIndex = 0;
    while (slotIndex < 5) {
        if (slotIndex == ((FldLmapMarkerWork *)work)->selectedSlot) {
            selectedResource = ((FldLmapMarkerWork *)work)->slotResources[slotIndex];
            ((ResrcRecord *)(selectedResource))->unk28 = ((ResrcRecord *)(selectedResource))->unk28 | 2;
        } else {
            otherResource = ((FldLmapMarkerWork *)work)->slotResources[slotIndex];
            ((ResrcRecord *)(otherResource))->unk28 = ((ResrcRecord *)(otherResource))->unk28 & ~2;
        }
        slotIndex += 1;
    }
    state = ((FldLmapMarkerWork *)work)->state;
    switch (state) {
    case 0:
        ((FldLmapMarkerWork *)work)->state = state + 1;
        break;
    case 1:
        break;
    case 2:
        cursor = (u8 *)mdlGetMatrix((void *)((s32)((ResrcRecord *)(markerWork->marker.data))->slotHandle[1]));
        coordinate = ((RwMatrixTag *)cursor)->pos.x;
        targetOffset = markerWork->targetSlot * (s32)sizeof(Vec3);
        cursor = (u8 *)(targetOffset + (s32)work);
        direction.x = ((Vec3 *)(cursor + MEMBER_OFFSET(FldLmapMarkerWork, positions)))->x - coordinate;
        cursor = (u8 *)mdlGetMatrix((void *)((s32)((ResrcRecord *)(markerWork->marker.data))->slotHandle[1]));
        coordinate = ((RwMatrixTag *)cursor)->pos.y;
        targetOffset = markerWork->targetSlot * (s32)sizeof(Vec3);
        cursor = (u8 *)(targetOffset + (s32)work);
        direction.y = ((Vec3 *)(cursor + MEMBER_OFFSET(FldLmapMarkerWork, positions)))->y - coordinate;
        cursor = (u8 *)mdlGetMatrix((void *)((s32)((ResrcRecord *)(markerWork->marker.data))->slotHandle[1]));
        coordinate = ((RwMatrixTag *)cursor)->pos.z;
        targetOffset = markerWork->targetSlot * (s32)sizeof(Vec3);
        cursor = (u8 *)(targetOffset + (s32)work);
        direction.z = ((Vec3 *)(cursor + MEMBER_OFFSET(FldLmapMarkerWork, positions)))->z - coordinate;
        RwV3dNormalize(&direction.x, &direction.x);
        direction.x = direction.x * ((FldLmapMarkerWork *)work)->speed;
        direction.y = direction.y * ((FldLmapMarkerWork *)work)->speed;
        direction.z = direction.z * ((FldLmapMarkerWork *)work)->speed;
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        cursor = (u8 *)mdlGetMatrix((void *)((s32)((ResrcRecord *)(markerWork->marker.data))->slotHandle[1]));
        coordinate = ((RwMatrixTag *)cursor)->pos.x;
        position.x = direction.x + coordinate;
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        cursor = (u8 *)mdlGetMatrix((void *)((s32)((ResrcRecord *)(markerWork->marker.data))->slotHandle[1]));
        coordinate = ((RwMatrixTag *)cursor)->pos.y;
        position.y = direction.y + coordinate;
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        cursor = (u8 *)mdlGetMatrix((void *)((s32)((ResrcRecord *)(markerWork->marker.data))->slotHandle[1]));
        coordinate = ((RwMatrixTag *)cursor)->pos.z;
        position.z = direction.z + coordinate;
        targetOffset = ((FldLmapMarkerWork *)work)->targetSlot * (s32)sizeof(Vec3);
        cursor = (u8 *)(targetOffset + (s32)work);
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        direction.x = ((Vec3 *)(cursor + MEMBER_OFFSET(FldLmapMarkerWork, positions)))->x - position.x;
        targetOffset = ((FldLmapMarkerWork *)work)->targetSlot * (s32)sizeof(Vec3);
        cursor = (u8 *)(targetOffset + (s32)work);
        direction.y = ((FldLmapMarkerWork *)work)->positions[((FldLmapMarkerWork *)work)->targetSlot].y - position.y;
        targetOffset = ((FldLmapMarkerWork *)work)->targetSlot * (s32)sizeof(Vec3);
        cursor = (u8 *)(targetOffset + (s32)work);
        direction.z = ((FldLmapMarkerWork *)work)->positions[((FldLmapMarkerWork *)work)->targetSlot].z - position.z;
        RwV3dNormalize(&direction.x, &direction.x);
        if (((FldLmapMarkerWork *)work)->direction.x * direction.x + ((FldLmapMarkerWork *)work)->direction.y * direction.y + ((FldLmapMarkerWork *)work)->direction.z * direction.z <= 0.0f) {
            targetOffset = ((FldLmapMarkerWork *)work)->targetSlot * (s32)sizeof(Vec3);
            cursor = (u8 *)(targetOffset + (s32)work);
            /* measured: retail output needs the raw pointer-cast access here; a typed field access
             * changes it. */
            position = ((FldLmapMarkerWork *)cursor)->positions[0];
            ((FldLmapMarkerWork *)work)->selectedSlot = ((FldLmapMarkerWork *)work)->targetSlot;
            ((FldLmapMarkerWork *)work)->targetSlot = -1;
            ((FldLmapMarkerWork *)work)->state = 1;
        }
        mdlTranslateMatrix((struct RwMatrix *)(((ResrcRecord *)(((FldLmapMarkerWork *)work)->marker.data))->slotHandleValue[1]), (const struct RwV3d *)(&position), 0);
        break;
    case 3:
        return -1;
    default:
        break;
    }
    return 0;
}

// FUN_00188EF0
void FldLmapMarkerTaskDestroy(u8 *task)
{
    jtbl_008873EC[0](((SdkTask *)task)->work);
}

/* Snapshot the five slot-resource positions and create the map-marker task. */
// FUN_00188F20
u8 *FldLmapMarkerTaskCreate(u8 *parent, s32 markerResource, u8 *slotResources)
{
    /* Each resource contributes one 12-byte position copied from its model matrix translation. */
    u8 *task;
    u8 *work;
    u8 *matrix;
    s32 slotIndex;

    chkmemAllocSiteTag(D_005F1EF8, 0x622);
    work = (u8 *)D_008873F4[0](1, 0x60, 0x40000);
    if (work == NULL) {
        return NULL;
    }
    task = (u8 *)kwlnTaskCreateChild((void *)(parent), (const void *)(D_005F2180), 0xF, 0, 0, FldLmapMarkerUpdate, FldLmapMarkerTaskDestroy, (u8 *)(work));
    ((FldLmapMarkerWork *)work)->marker.value = markerResource;
    ((FldLmapMarkerWork *)work)->slotResources = (u8 **)slotResources;
    ((FldLmapMarkerWork *)work)->targetSlot = -1;
    ((FldLmapMarkerWork *)work)->selectedSlot = -1;
    slotIndex = 0;
    while (slotIndex < 5) {
        matrix = (u8 *)mdlGetMatrix((void *)((s32)((ResrcRecord *)(((u8 **)slotResources)[slotIndex]))->slotHandle[1]));
        ((FldLmapMarkerWork *)work)->positions[slotIndex] = *(Vec3 *)&((RwMatrixTag *)(matrix))->pos;
        slotIndex += 1;
    }
    return task;
}

/* Move or snap the marker to a slot; speed zero selects the immediate path. */
// FUN_00189060
void FldLmapMarkerSetTarget(u8 *task, s32 slotIndex, f32 speed)
{
    FldLmapMarkerWork *markerWork;
    f32 *direction;
    s32 state;
    u8 *work;
    work = ((SdkTask *)task)->work;
    markerWork = (FldLmapMarkerWork *)work;
    ((FldLmapMarkerWork *)work)->speed = speed;
    state = ((FldLmapMarkerWork *)work)->state;
    if (((state != 1) || (((FldLmapMarkerWork *)work)->selectedSlot != slotIndex)) && ((state != 2) || (((FldLmapMarkerWork *)work)->targetSlot != slotIndex))) {
        if (speed != 0.0f) {
            /* measured: retail output needs the raw pointer-cast access here; a typed field access
             * changes it. */
            markerWork->targetSlot = slotIndex;
            ((FldLmapMarkerWork *)work)->selectedSlot = -1;
            ((FldLmapMarkerWork *)work)->direction.x = MEMBER(f32, (u8 *)(markerWork->targetSlot * (s32)sizeof(Vec3)) + (u32)work, FldLmapMarkerWork, positions[0].x) - ((RwMatrixTag *)((u8 *)mdlGetMatrix((void *)(((ResrcRecord *)(markerWork->marker.data))->slotHandleValue[1]))))->pos.x;
            ((FldLmapMarkerWork *)work)->direction.y = MEMBER(f32, (u8 *)(markerWork->targetSlot * (s32)sizeof(Vec3)) + (u32)work, FldLmapMarkerWork, positions[0].y) - ((RwMatrixTag *)((u8 *)mdlGetMatrix((void *)(((ResrcRecord *)(markerWork->marker.data))->slotHandleValue[1]))))->pos.y;
            ((FldLmapMarkerWork *)work)->direction.z = MEMBER(f32, (u8 *)(((FldLmapMarkerWork *)work)->targetSlot * (s32)sizeof(Vec3)) + (u32)work, FldLmapMarkerWork, positions[0].z) - ((RwMatrixTag *)((u8 *)mdlGetMatrix((void *)(((ResrcRecord *)(((FldLmapMarkerWork *)work)->marker.data))->slotHandleValue[1]))))->pos.z;
            direction = (f32 *)(work + MEMBER_OFFSET(FldLmapMarkerWork, direction));
            RwV3dNormalize(direction, direction);
            ((FldLmapMarkerWork *)work)->state = 2;
            return;
        }
        ((FldLmapMarkerWork *)work)->targetSlot = -1;
        ((FldLmapMarkerWork *)work)->selectedSlot = slotIndex;
        mdlTranslateMatrix((struct RwMatrix *)(((ResrcRecord *)(((FldLmapMarkerWork *)work)->marker.data))->slotHandleValue[1]), (const struct RwV3d *)((work + (slotIndex * (s32)sizeof(Vec3)) + MEMBER_OFFSET(FldLmapMarkerWork, positions))), 0);
    }
}

/* Interpolate camera eye and target toward a slot pose, then snap at the final frame. */
// FUN_001891D0
s32 FldLmapPathUpdate(u8 *task)
{
    f32 *slotTargetZColumn;
    f32 *slotTargetYColumn;
    f32 *slotTargetXColumn;
    f32 *slotEyeZColumn;
    f32 *slotEyeYColumn;
    f32 *slotEyeXColumn;
    FldLmapPathWork *pathWork;
    /* Eye/target constants sit in interleaved 24-byte pose records. */
    f32 direction[3];
    f32 progress;
    f32 targetDistance;
    f32 eyeDistance;
    s32 eyeOffset;
    s32 targetOffset;
    s32 nextFrame;
    s32 state;
    u8 *work;
    u8 *cameraPose;
    u8 *target;
    u8 *eye;

    work = ((SdkTask *)task)->work;

    pathWork = (FldLmapPathWork *)work;
    kwlnGetCamera();
    state = ((FldLmapPathWork *)work)->state;
    switch (state) {
    case 0:
        ((FldLmapPathWork *)work)->state = state + 1;
        break;
    case 1:
        break;
    case 2:
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        progress = sinf((iGpffff84a4 * (f32)pathWork->frame) / (f32)pathWork->duration);
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        eyeOffset = pathWork->targetSlot * (s32)sizeof(FldLmapCameraPose);
        slotEyeZColumn = (f32 *)((u8 *)D_005F2198 + eyeOffset);
        slotEyeYColumn = (f32 *)((u8 *)D_005F2194 + eyeOffset);
        slotEyeXColumn = (f32 *)((u8 *)D_005F2190 + eyeOffset);
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        direction[0] = *slotEyeXColumn - pathWork->eye.x;
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        direction[1] = *slotEyeYColumn - pathWork->eye.y;
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        direction[2] = *slotEyeZColumn - pathWork->eye.z;
        eyeDistance = operandOrderMultiply(RwV3dNormalize(&direction[0], &direction[0]), progress);
        direction[0] = direction[0] * eyeDistance;
        direction[1] = direction[1] * eyeDistance;
        direction[2] = direction[2] * eyeDistance;
        ((FldLmapPathWork *)work)->eye.x = ((FldLmapPathWork *)work)->eye.x + direction[0];
        ((FldLmapPathWork *)work)->eye.y = ((FldLmapPathWork *)work)->eye.y + direction[1];
        ((FldLmapPathWork *)work)->eye.z = ((FldLmapPathWork *)work)->eye.z + direction[2];
        targetOffset = ((FldLmapPathWork *)work)->targetSlot * (s32)sizeof(FldLmapCameraPose);
        slotTargetZColumn = (f32 *)((u8 *)D_005F21A4 + targetOffset);
        slotTargetYColumn = (f32 *)((u8 *)D_005F21A0 + targetOffset);
        slotTargetXColumn = (f32 *)((u8 *)D_005F219C + targetOffset);
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        direction[0] = *slotTargetXColumn - pathWork->target.x;
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        direction[1] = *slotTargetYColumn - pathWork->target.y;
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        direction[2] = *slotTargetZColumn - pathWork->target.z;
        targetDistance = operandOrderMultiply(RwV3dNormalize(&direction[0], &direction[0]), progress);
        direction[0] = direction[0] * targetDistance;
        direction[1] = direction[1] * targetDistance;
        direction[2] = direction[2] * targetDistance;
        ((FldLmapPathWork *)work)->target.x = ((FldLmapPathWork *)work)->target.x + direction[0];
        ((FldLmapPathWork *)work)->target.y = ((FldLmapPathWork *)work)->target.y + direction[1];
        ((FldLmapPathWork *)work)->target.z = ((FldLmapPathWork *)work)->target.z + direction[2];
        K_ClumpLookAtBasis((u8 *)kwlnGetCamera(), work + MEMBER_OFFSET(FldLmapPathWork, eye), work + MEMBER_OFFSET(FldLmapPathWork, target), 0);
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        nextFrame = pathWork->frame + 1;
        /* measured: retail output needs the raw pointer-cast access here; a typed field access
         * changes it. */
        pathWork->frame = nextFrame;
        if (((FldLmapPathWork *)work)->duration < nextFrame) {
            /* measured: retail output needs the raw pointer-cast access here; a typed field access
             * changes it. */
            cameraPose = (u8 *)D_005F2190 + (pathWork->targetSlot * (s32)sizeof(FldLmapCameraPose));
            K_ClumpLookAtBasis((u8 *)kwlnGetCamera(), cameraPose, cameraPose + MEMBER_OFFSET(FldLmapCameraPose, target), 0);
            eye = (u8 *)D_005F2190 + (((FldLmapPathWork *)work)->targetSlot * (s32)sizeof(FldLmapCameraPose));
            /* measured: retail output needs the raw pointer-cast access here; a typed field access
             * changes it. */
            pathWork->eye = *(Vec3 *)eye;
            target = (u8 *)D_005F219C + (((FldLmapPathWork *)work)->targetSlot * (s32)sizeof(FldLmapCameraPose));
            /* measured: retail output needs the raw pointer-cast access here; a typed field access
             * changes it. */
            pathWork->target = *(Vec3 *)target;
            ((FldLmapPathWork *)work)->frame = 0;
            ((FldLmapPathWork *)work)->state = 1;
        }
        break;
    case 3:
        return -1;
    default:
        break;
    }
    return 0;
}

// FUN_00189520
void FldLmapPathTaskDestroy(u8 *task)
{
    jtbl_008873EC[0](((SdkTask *)task)->work);
}

/* Create an idle map-camera path task with no target slot. */
// FUN_00189550
u8 *FldLmapPathTaskCreate(u8 *parent)
{
    u8 *work;
    u8 *task;

    chkmemAllocSiteTag(D_005F1EF8, 0x735);
    work = (u8 *)D_008873F4[0](1, 0x34, 0x40000);
    if (work == NULL) {
        return NULL;
    }
    task = (u8 *)kwlnTaskCreateChild((void *)(parent), (const void *)(D_005F2180), 0xF, 0, 0, FldLmapPathUpdate, FldLmapPathTaskDestroy, (u8 *)(work));
    ((FldLmapPathWork *)work)->targetSlot = -1;
    return task;
}

