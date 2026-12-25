#include "field_resource_support_api.h"
#include "field_resource_scene_api.h"
#include "field_resource_load_api.h"
#include "mdl_render_pass_api.h"
#include "field_scene_query_api.h"
#include "mdl_effect_clone_unique_api.h"
#include "mdl_clone_object_api.h"
#include "mdl_matrix_translate_api.h"
#include "k_clump_material_query_internal.h"
#include "field_resource_destroy_internal.h"
#include "mdl_effect_destroy_api.h"
#include "k_draw_roll_api.h"
#include "k_draw_pitch_api.h"
#include "k_clump_texture_list_internal.h"
#include "k_draw_yaw_internal.h"
#include "model_clump_color_api.h"
#include "sdk_filer_request_api.h"
#include "model_prepare_internal.h"
#include "model_lifetime_layer_api.h"
#include "h_cdvd_lookup_internal.h"
#include "h_cdvd.h"
#include "h_cdvd_directory_internal.h"
#include "runtime_debug_site_internal.h"
#include "member_access.h"
#include "byte_address_internal.h"
#include "primitive_queue_internal.h"
#include "Kosaka/k_fldResource_internal.h"
#include "resrc_manager_internal.h"
#include "h_cdvd_request_internal.h"
#include "rw_types_internal.h"
#include "model_motion_internal.h"
#include "texture_callback_internal.h"
#include "include_asm.h"
#include "Kosaka/k_clump_property_internal.h"
/* Original translation unit k_fldResource.c (from __FILE__ assert strings). */
#include "type.h"
#include "scene_event_internal.h"
#include "model_matrix_internal.h"
#include "rw/ps2/ostypes.h"
#include "field_frame_internal.h"
#include "rw/plcore/barenderstate.h"

typedef struct RwMatrixTolerance {
    f32 Normal;
    f32 Orthogonal;
    f32 Identity;
} RwMatrixTolerance;

typedef RwV3d Vec3;
typedef struct RwFrame RwFrame;
typedef struct RwCamera RwCamera;
typedef struct RpWorld RpWorld;
typedef struct RpLight RpLight;
typedef struct RwRGBAReal RwRGBAReal;
typedef struct RwMatrixTag RwMatrix;
typedef enum RwOpCombineType {
    rwCOMBINEREPLACE = 0,
    rwCOMBINEPRECONCAT,
    rwCOMBINEPOSTCONCAT,
    rwOPCOMBINETYPEFORCEENUMSIZEINT = 0x7FFFFFFF
} RwOpCombineType;
typedef RwRGBAReal Vec4;

extern s32 sprintf(char *dst, const char *format, ...);
extern s32 func_00440b68(const char *format, ...);
extern u8 *sdkOtQueueClumpPrimaryPass(u8 *list, s32 stateId);
extern u8 *sdkOtQueueClumpSecondaryPass(u8 *list, s32 stateId);
extern u8 *PrimQueueSkyStateEnter(u8 *list, s32 stateId);
extern void func_003e9d50(s32 frame, void *axis, f32 angle, s32 combine);
extern void FldResource_BeginDrawState(u8 *command, u8 *resource);
extern s32 K_Clump_CountIntUsrData(void *object, const char *name);

extern void mdlEffectSetEulerRotation(s32 object, f32 angleX, f32 angleY, f32 angleZ);
extern void func_003c9d40(void *);
extern void func_003c0700(void *);

extern void func_003bbb60(void *);
extern void (*jtbl_008873EC[])(void *ptr);
extern u8 *sdkOtQueueClump(u8 *list, s32 stateId);
extern u8 *sdkOtQueueWorld(u8 *list, s32 stateId);
extern s32 kwlnGetCamera(void);
extern s32 K_Clump_GetWorld(void);
extern u8 *K_Clump_GetLightA(void);
extern u8 *K_Clump_GetLightB(void);
extern u8 *K_Clump_GetLightC(void);
extern u32 func_003e8110(u32 camera);
extern u32 func_003e8120(u32 camera);
extern RpWorld *func_003cbf30(RpWorld *world, RpLight *light);
extern RpWorld *func_003cbe80(RpWorld *world, RpLight *light);
extern s32 func_003cbc60(s32 world, u8 *camera);
extern RpWorld *func_003cbc10(RpWorld *world, RwCamera *camera);
extern RpLight *func_003c38b0(RpLight *light, const RwRGBAReal *color);
extern RwFrame *func_003e9cb0(RwFrame *frame, const RwMatrix *transform, RwOpCombineType combine);

extern RwMatrix *func_003e9700(RwFrame *frame);
extern s32 mdlEffectCreateFromResource(s32 resource);
extern void *memset(void *dst, s32 value, u32 size);
extern s32 func_003e2f60(s32, s32, s32 *);
extern s32 func_003df3c0(s32, s32 *);
extern void func_003e2ce0(s32, u32);
extern void func_003e2e40(s32, s32);
extern s32 func_003dc370(void *);
extern void func_003ef1b0(s32);
extern RwBool (*D_00887300[])(RwRenderState state, void *value);
extern u8 *resrcMngGetColorValue(void);
extern u8 *resrcMngGetColorTarget(void);
extern u8 *resrcMngGetTransform(void);
extern RwBool RpSkyRenderStateSet(s32 state, void *payload);
extern s32 iGpffffba48;
extern u8 iGpffffba4c;
extern u8 iGpffffba50;
extern u8 iGpffffba54;
extern u8 iGpffffba58;
extern void *sdkClumpCreateBuckets(void *sourceClump);
extern void func_003db550(u8 *, u8 *);
extern char D_005EFCE0[];
extern char D_005EFD00[];
extern char D_005EFD80[];
extern char D_005EFD98[];
extern char D_005EFDA8[];
extern char D_005EFDB8[];
extern char D_005EFDC8[];
extern char D_005EFDD8[];
extern char D_005EFDE8[];
extern char D_005EFE00[];
extern char D_005EFE10[];
extern char iGpffff9e10;
extern void strcat(char *dst, char *src);
extern void *mdlCreateModelObjectFromData(u32 type, u16 id, void *resource, u32 flags);
extern void *mdlCreateModelObjectFromMemory(u32 type, u16 id, void *memory, u32 size, u32 flags);
extern s32 FldMap_IsInBandA(s32 fieldId, s32 roomId);
extern s32 FldMap_IsInBandB(s32 fieldId, s32 roomId);
extern u8 *FldStepLoadFilePair(s32 fieldId, s32 roomId);
extern s32 *MT_Scene_GetFrameState(void);

extern s32 atoi(const char *);
extern void strcpy(char *dst, char *src);
extern void *(*D_008873F4[])(size_t, size_t, u32);
extern s8 D_00754D88[];
extern s32 chkmemGetBytes(void);
extern s32 func_003c0520(s32);

extern void mdlEffectSetChildPositionVec(void *object, f32 *position);
extern RwBool RwEngineGetMatrixTolerances(RwMatrixTolerance *tolerance);
extern RwMatrix *RwMatrixOptimize(RwMatrix *matrix, const RwMatrixTolerance *tolerance);
extern RwFrame *func_003e9680(RwFrame *frame);
extern RwMatrix *func_003e0f80(void);
extern RwBool func_003e0f40(RwMatrix *matrix);
extern RwMatrix *RwMatrixRotate(RwMatrix *matrix, const Vec3 *axis, f32 angle, RwOpCombineType combine);
extern Vec3 *func_003e42a0(Vec3 *pointOut, const Vec3 *pointIn, const RwMatrix *matrix);

extern s64 D_005EFE28[];
extern f32 D_005EFE30[];
extern u8 *iGpffff9db0;
extern u8 D_005EFD20[];
extern u8 D_005EFD40[];
extern u8 D_005EFD60[];
extern s64 D_005EFE38[];
extern f32 D_005EFE40[];
extern char D_005EFC60[];
extern u8 D_005EFC80[];
extern s32 iGpffffb200;   /* gp - 0x4E00 = 0x007642F0 */
extern s32 iGpffffb204;   /* gp - 0x4DFC = 0x007642F4 */
extern u8 iGpffff9df0;    /* gp - 0x6210 = 0x00762EE0 */
extern char D_005EFC90[];
extern u8 D_005F0590[];
extern u8 D_005F0591[];
extern u8 D_005F05B8[];
extern s32 D_007E8060[];
extern s32 iGpffffb208;   /* gp - 0x4DF8 = 0x007642F8 */


/* The 0x12C-byte load allocation contains the path and asynchronous readers. */
typedef struct FldResourceLoadWork {
    char path[0x80];
    s32 directory;
    s32 textureReader;
    u8 pad88[4];
    u32 worldCount;
    s32 worldReaders[4];
    u32 clumpCount;
    s32 clumpReaders[32];
    s32 animationReader;
    s32 textureNames;
} FldResourceLoadWork;

/* Field loader work: captures are re-read at the asynchronous phase boundaries. */
typedef struct FldResourceWork {
    s32 majorId;
    s32 minorId;
    u8 pad08[4];
    s32 flags;
    s16 variant;
    s16 environmentId;
    u8 pad14[0x10];
    s32 resourceCount;           /* 0x24 */
    s32 resources[24];           /* 0x28..0x87 */
    s32 queueFlags;              /* 0x88 */
    s32 textureNames;            /* 0x8C */
    u8 pad90[4];
    s32 state;                   /* 0x94 */
    s32 queuedCount;             /* 0x98 */
    struct { s16 majorId, minorId; } queuedIds[16]; /* 0x9C */
    s32 environmentFile;         /* 0xDC */
} FldResourceWork;

typedef char FldResourceEntrySize[sizeof(FldResourceEntry) == 0x18 ? 1 : -1];
typedef char FldResourceSize[sizeof(FldResource) == 0xAB0 ? 1 : -1];
typedef char FldResourceLoadWorkSize[sizeof(FldResourceLoadWork) == 0x12C ? 1 : -1];

/* Open the primary field directory once for the requested major/minor IDs. */
// FUN_0014EED0
void FldResource_OpenPrimaryFile(s32 majorId, s32 minorId)
{
    char path[0x40];

    if (iGpffffb200 == 0) {
        sprintf(path, D_005EFC60, (u16)majorId, (u16)minorId);
        func_00440b68((const char *)&iGpffff9df0, (const char *)D_005EFC80, 0x9E);
        iGpffffb200 = (s32)H_Cdvd_AcquireDirectory((u8 *)(path), 1);
    }
}

/* Return ready when no primary directory is pending or its load has completed. */
// FUN_0014EF40
s32 FldResource_IsPrimaryFileLoaded(void)
{
    if (iGpffffb200 == 0) {
        return 1;
    }
    return (s32)H_Cdvd_IsFileLoaded((struct HCdvd *)(iGpffffb200)) != 0;
}

/* Return ready when no secondary directory is pending or its load has completed. */
// FUN_0014EF80
s32 FldResource_IsSecondaryFileLoaded(void)
{
    if (iGpffffb204 == 0) {
        return 1;
    }
    return (s32)H_Cdvd_IsFileLoaded((struct HCdvd *)(iGpffffb204)) != 0;
}


typedef struct FldResourcePreset
{
    u8 ordinaryCount;
    u8 specialCount;
    s8 minorIds[10];
} FldResourcePreset;

/* One-byte preset index read from the packed map after the preset records. */
typedef struct FldResourcePresetIndex { u8 preset; } FldResourcePresetIndex;

/* Three 12-byte records at 0x005F0590; the field-index map is at 0x005F05B8. */
extern const FldResourcePreset fldResourcePresets[3];

/* Queue field resources from the ordinary/special preset or the requested major/minor pair; each
 * work capture belongs to one append. */
#pragma push
/* Append preset or explicit field ID pairs to the loader queue. Typed queued-ID and table cursors
 * keep retail's append/copy order. */
// FUN_0014EFC0
/* measured: retail hoists the loop bases out of the loops, which needs only loop-invariant motion. */
#pragma opt_loop_invariants on
void FldResource_QueueFieldResources(s32 majorId, s32 minorId)
{
    const s32 *resourceReference;
    char specialPath[0x40];
    char fieldPath[0x40];
    s32 presetMajorId;
    s32 resourceCount;
    u8 *work;
    ((FldResourceWork *)iGpffff9db0)->resourceCount = 0;
    ((FldResourceWork *)iGpffff9db0)->state = 0;
    memset(((FldResourceWork *)iGpffff9db0)->queuedIds, 0, sizeof(((FldResourceWork *)iGpffff9db0)->queuedIds));
    if (FldMap_IsInBandA(majorId, minorId) || FldMap_IsInBandB(majorId, minorId)) {
        if (FldMap_IsInBandB(majorId, minorId)) {
            presetMajorId = (u16)((u16)majorId - 0x14);
            ((FldResourceWork *)iGpffff9db0)->queueFlags |= 0x80000000;
            resourceCount = (s32)FldStepLoadFilePair(majorId, minorId);
            ((FldFrame *)MT_Scene_GetFrameState())->hbnHandle = (u8 *)resourceCount;
            resourceCount = D_005F0591[D_005F0590[(u16)presetMajorId] * 12];
        } else {
            presetMajorId = (u16)majorId;
            resourceCount = fldResourcePresets[D_005F0590[presetMajorId]].ordinaryCount;
        }
        work = iGpffff9db0;
        if (((FldResourceWork *)work)->queueFlags & 0x80000000) {
            if (iGpffffb204 == 0) {
                sprintf(specialPath, D_005EFC90, (s16)majorId, (s16)minorId);
                func_00440b68((const char *)&iGpffff9df0, (const char *)D_005EFC80, 0xC9);
                iGpffffb204 = (s32)H_Cdvd_AcquireDirectory((u8 *)(specialPath), 1);
            }
            {
                s32 i;
                i = resourceCount - 1;
                for (; i >= 0; i--) {
                    work = iGpffff9db0;
                    ((FldResourceWork *)(work + ((FldResourceWork *)work)->queuedCount * 4))->queuedIds[0].majorId = (s16)presetMajorId;
                    work = iGpffff9db0;
                    /* Both predicates normalize the major ID to40..59. */
                    ((FldResourceWork *)(work + ((FldResourceWork *)work)->queuedCount * 4))->queuedIds[0].minorId =
                        ((const FldResourcePreset *)(D_005F0590 + D_005F05B8[(u16)presetMajorId - 0x28] * 12))->minorIds[i];
                    ((FldResourceWork *)iGpffff9db0)->queuedCount += 1;
                }
            }
        } else {
            ((FldResourceWork *)work)->resourceCount = resourceCount;
            {
                s32 i;
                u32 offset;
                i = 0;
                for (; work = iGpffff9db0, i < ((FldResourceWork *)work)->resourceCount; i++) {
                    offset = i * sizeof(s32);
                    resourceReference = (const s32 *)((const u8 *)D_007E8060 + offset);
                    ((FldResourceWork *)(work + offset))->resources[0] = *resourceReference;
                }
            }
            ((FldResourceWork *)work)->state = 4;
        }
    } else {
        if (iGpffffb204 == 0) {
            sprintf(fieldPath, D_005EFC90, (s16)majorId, (s16)minorId);
            func_00440b68((const char *)&iGpffff9df0, (const char *)D_005EFC80, 0xC9);
            iGpffffb204 = (s32)H_Cdvd_AcquireDirectory((u8 *)(fieldPath), 1);
        }
        work = iGpffff9db0;
        /* byteAddressAdd keeps retail's operand order when forming the queued-ID address. */
        ((FldResourceWork *)byteAddressAdd(((FldResourceWork *)work)->queuedCount * 4, work))->queuedIds[0].majorId = (s16)majorId;
        work = iGpffff9db0;
        ((FldResourceWork *)byteAddressAdd(((FldResourceWork *)work)->queuedCount * 4, work))->queuedIds[0].minorId = (s16)minorId;
        ((FldResourceWork *)iGpffff9db0)->queuedCount += 1;
    }
    iGpffffb208 = chkmemGetBytes();
}
#pragma pop
#pragma push
/* measured: O1 keeps retail's pointer and offset lifetimes in the publication loop. */
#pragma optimization_level 1
/* Treat a missing file as ready; otherwise query asynchronous file completion. */
static inline s32 fldResourceIsReady(u8 *file)
{
    if (file == NULL) {
        return 1;
    }
    if ((s32)H_Cdvd_IsFileLoaded((struct HCdvd *)((s32)file)) != 0) {
        return 1;
    }
    return 0;
}

/* Return the supplied missing-file result or query asynchronous file completion. */
static inline s32 fldResourceIsReadyWithDefault(u8 *file, s32 one)
{
    if (file == NULL) {
        return one;
    }
    if ((s32)H_Cdvd_IsFileLoaded((struct HCdvd *)((s32)file)) != 0) {
        return 1;
    }
    return 0;
}

/* Advance asynchronous resource, grid, NPC, camera and environment phases; return one at
 * completion. */
// FUN_0014F310
s32 FldResource_StepPartLoad(s32 majorId, s32 minorId) {
    s32 *specialResourceSlot;
    s32 *ordinaryResourceSlot;
    /* Only the fields read while opening the primary FBN are described. */
    typedef struct FldPartReadWork {
        s32 majorId;                    /* 0x00, narrowed to u16 for the FBN */
        s32 minorId;                    /* 0x04, narrowed to u16 for the FBN */
        u8 unknown08[8];
        s16 variant;                    /* 0x10 */
        u8 unknown12[0x16];
        u8 *primaryResource;            /* 0x28 */
    } FldPartReadWork;
    typedef struct FldResourceFbn {
        u8 unknown000[0xA48];
        u8 *file;                       /* 0xA48 */
        u8 *data;                       /* 0xA4C */
    } FldResourceFbn;
    /* The matrix layout is the 64-byte RenderWare matrix from bamatrix.h. */
    typedef struct FldResourceCameraTransform {
        Vec3 right;
        u32 flags;
        Vec3 up;
        u32 pad1;
        Vec3 at;
        u32 pad2;
        Vec3 pos;
        u32 pad3;
    } FldResourceCameraTransform;
    typedef char FldResourceCameraTransformSize[
        sizeof(FldResourceCameraTransform) == 0x40 ? 1 : -1];

    extern void *FldRc_CreateResource(s16 majorId, s16 minorId);
    extern void FldResource_RequestEntryLoads(u8 *resource);
    extern s32 FldFbnReadTable(u8 *file, u8 **cachedDataOut, s32 field, s32 room, s16 variant);
    extern s32 FldResource_TryInstallEntries(u8 *resource);

    extern s32 FldMap_IsCurrentInBandB(void);
    extern s32 FldMap_IsCurrentInBandA(void);
    extern void resrcMngResetRenderSlots(void);
    extern void resrcMngSetDrawEnabled(s32 enabled, s32 includeFieldModels);
    extern s32 FldEnvOpenFile(s32 room);
    extern s32 FldEnvironmentLoad(u8 *file, s32 room);
    extern s32 FldCamOpenFile(void);
    extern s32 FldCamReadRecord(u8 *file, u8 *cameraMatrixOut, u8 *slotMatrixOut, f32 *fovOut, s32 *curveOut, u8 *viewOffsetOut, f32 *viewDistanceOut, f32 *cameraValueOut, s32 *slotIdsOut, s32 *slotVectorsOut);
    /* lint: allow H011 -- retail passes an already-u16-masked ID as a word;
     * the provider consumes that same u16 ID. */
    extern void MT_Scene_SetResPlacement(s32 resourceId, u8 *position, u8 *angles);
    /* lint: allow H011 -- the final arguments are array addresses; the provider memcpys 0x20 and
     * 0x180 bytes from them. */
    extern s32 MT_Scene_CreateCameraRes(u16 resourceId, s32 cameraKind, f32 cameraValue, u8 *firstMatrixInput, u8 *secondMatrixInput, u8 *position, f32 nearValue, f32 farValue, s8 *parameters, Vec3 *data);
    extern u8 *MT_Scene_GetResListHead(s32 resourceType);
    // lint: allow H011 -- measured: a u16 prototype makes FldResource_StepPartLoad mask the wide id
    // arguments, which retail does not do.
    extern u8 *MT_Scene_GetRes(s32 resTypeId);
    extern void MT_Scene_DestroyRes(u16 resTypeId);
    extern s32 MT_Scene_CreateModelFldRes(u16 resourceId, s32 model);
    extern s32 MT_Scene_CreateRes11(u16 resourceId, s32 model);
    /* lint: allow H011 -- the provider stores the resource pointer unchanged; its s32 parameter
     * carries a 32-bit address. */
    extern u8 *FldHbnOpenData(s32 fieldId, s32 roomId);
    extern s32 FldHbnReadData(u8 *request, u16 **destination, s32 fieldId, s32 roomId);
    extern void FldHbnSpawnLights(u8 *header, s32 mode);
    extern u8 *FldFbnOpenData(s32 field, s32 room, s16 variant);
    /* lint: allow H011 -- retail supplies a signed halfword variant; the
     * provider's only use narrows its s32 parameter to s16 for the filename. */
    extern s32 FldFbnApplyTable(u8 *file, u8 *cachedData);
    extern s32 FldStepLoadHandleIsDone(u8 *handle);
    extern void FldStepLoadHandleDestroy(u8 *handle);
    extern s32 NpcTable_RequestSceneTable(void);
    extern s32 NpcTable_InstallSceneTable(u8 *request);
    extern s32 NpcTable_RequestSecondaryTable(void);
    extern s32 NpcTable_InstallSecondaryTable(u8 *request);
    extern s32 FldStepIndex(void);
    extern s32 fldStepRestoreBoard(s32 stepIndex);
    extern s32 fldStepSaveBoard(s32 stepIndex);
    extern void FldCellCreateGrid(void);
    extern void FldStepRefreshBandResVisibility(void);
    extern void FldBoardGenerate(s32 mode, s32 seed, s32 unused);

    extern s32 FldRcClumpSetMipmapTex(u8 *clump, s32 textureHandle);
    extern s32 func_003ef6d0(void);
    extern s32 func_003ef650(s32 majorId, u8 *minorId);
    extern void memcpy(void *dst, const void *src, s32 size);
    extern u8 *func_003e8180(u8 *majorId, f32 minorId);
    extern s32 D_007D24E0[];
    extern s32 D_007D24E8[];
    extern u8 D_005EFCB0[];
    u16 *hbnData;
    f32 fieldOfView;
    s32 cameraKind;
    f32 cameraValue60;
    f32 cameraValue64;
    SVec3 angles;
    Vec3 cameraPosition;
    FldResourceCameraTransform cameraMatrix;
    FldResourceCameraTransform secondaryCameraMatrix;
    s8 cameraEntries[0x20];
    Vec3 cameraEntryPositions[0x20];
    u8 *queuedWork;
    u8 *modelResource;
    u8 *nextEffectResource;
    u8 *lightWork;
    s32 modelId;
    u8 *pairCursor;
    u8 *ordinaryHbnResource;
    u8 *primaryOpenWork;
    u8 *partOpenResource;
    uintptr_t initialPrimary;
    u8 *partReadResource;
    u8 *partApplyResource;
    u8 *primaryReloadWork;
    u8 *partReloadResource;
    uintptr_t reloadedPrimary;
    u8 *reloadedReadResource;
    u8 *primaryApplyResource;
    u8 *reloadedApplyResource;
    u8 *environmentReloadWork;
    u8 *hbnOpenResource;
    u8 *gridHbnWork;
    u8 *bandHbnResource;
    u8 *modelEntryCursor;
    u8 *sceneModelResource;
    u8 *effectEntryCursor;
    u8 *sceneEffectResource;
    u8 *environmentWork;
    u8 *hbnQueueWork;
    u8 *ordinaryLightWork;
    u8 *modelFrameResource;
    u8 *environmentOpenWork;
    u8 *cameraOpenWork;
    u8 *cameraReadWork;
    u8 *partOpenWork;
    FldPartReadWork *initialPartWork;
    u8 *partReadWork;
    u8 *partApplyWork;
    u8 *partReloadWork;
    FldPartReadWork *reloadedPartWork;
    u8 *reloadedReadWork;
    u8 *reloadedApplyWork;
    u8 *queuePopWork;
    u8 *fieldWaitWork;
    u8 *fieldParseWork;
    u8 *fieldPollWork;
    u8 *fieldCountWork;
    u8 *minorIdWork;
    u8 *entryRequestWork;
    u8 *entryInstallWork;
    u8 *secondaryFile;
    u8 *effectFrameResource;
    u8 *cameraFile;
    u8 *environmentFile;
    u8 *primaryFile;
    u8 *fieldFile;
    u8 *initializedWork;
    u8 *completedSecondaryFile;
    u8 *mipmapWork;
    u8 *effectCountResource;
    s32 ordinaryPublishIndex;
    u8 *ordinaryPublishWork;
    s32 ordinaryPublishOffset;
    u8 *ordinaryDestination;
    u8 *ordinaryIndexTable;
    s32 ordinaryPreset;
    s32 ordinaryResource;
    u8 *ordinaryCountTable;
    s32 specialPublishIndex;
    u8 *specialPublishWork;
    s32 specialPublishOffset;
    u8 *specialDestination;
    u8 *specialIndexTable;
    s32 specialPreset;
    s32 specialResource;
    u8 *specialCountTable;
    u8 *effectResource;
    u8 *nextModelResource;
    u8 *frameMatrix;
    u32 *frameCount;
    u8 *hbnEntry;
    s32 spawnColumn;
    s32 pickRow;
    s32 modelClump;
    s32 effectId;
    s32 spawnRow;
    s32 pickColumn;
    s32 partApplyIndex;
    s32 reloadedApplyIndex;
    s32 spawnRowOffset;
    s32 pickRowOffset;
    s32 bandHbnOffset;
    s32 ordinaryHbnOffset;
    s32 partOpenOffset;
    s32 partReloadOffset;
    s32 entryPendingCount;
    s32 hbnOpenIndex;
    s32 partReadIndex;
    s32 partApplyPendingCount;
    s32 reloadedReadIndex;
    s32 reloadedApplyPendingCount;
    u32 modelFrameIndex;
    u32 effectFrameIndex;
    s32 reloadedApplyOffset;
    s32 hbnOpenOffset;
    s32 gridData;
    s32 spawnColumnOffset;
    s32 pickColumnOffset;
    s32 gridHbnFile;
    s32 modelFrameOffset;
    s32 effectFrameOffset;
    s32 partApplyOffset;
    s32 entryRequestIndex;
    s32 partReloadIndex;
    s32 reloadedReadPendingCount;
    s32 entryInstallIndex;
    s32 gridPendingCount;
    s32 bandHbnIndex;
    s32 bandLightIndex;
    s32 ordinaryHbnIndex;
    s32 ordinaryLightIndex;
    s32 partOpenIndex;
    s32 partReadPendingCount;
    s32 textureNames;
    u8 cellValue;
    u8 cellKind;
    s32 loadState;
    s32 allocatedBytes;
    s32 frameKind;
    s32 pendingCount;
    s32 readyCount;
    s32 loadResult;
    s32 one;
    s32 phaseResult;

    loadState = (s32)(((FldResourceWork *)iGpffff9db0)->state);
    if (loadState == 999) goto completed;
    if (loadState == 41) goto waitReloadedEnvironment;
    if (loadState == 40) goto loadEnvironment;
    if (loadState == 32) goto waitReloadedParts;
    if (loadState == 31) goto readReloadedParts;
    if (loadState == 30) goto reloadParts;
    if (loadState == 13) goto waitParts;
    if (loadState == 12) goto readParts;
    if (loadState == 11) goto loadParts;
    if (loadState == 10) goto readCamera;
    if (loadState == 9) goto waitEnvironment;
    if (loadState == 8) goto readHbnResources;
    if (loadState == 7) goto readGrid;
    if (loadState == 6) goto prepareGrid;
    if (loadState == 5) goto waitNpcTables;
    if (loadState == 4) goto loadNpcTables;
    if (loadState == 3) goto waitResourceInitialization;
    if (loadState == 2) goto initializeResources;
    one = 1;
    if (loadState == one) goto waitFieldResource;
    switch (loadState) {
    case 0: goto loadFieldResource;
    default: goto pending;
    }
loadFieldResource:
            if (fldResourceIsReadyWithDefault((u8 *)iGpffffb200, one) == 0) {
                return 0;
            }
            if (fldResourceIsReady((u8 *)iGpffffb204) == 0) {
                return 0;
            }
            queuePopWork = (u8 *)(iGpffff9db0);
            ((FldResourceWork *)queuePopWork)->queuedCount = (s32) (((FldResourceWork *)queuePopWork)->queuedCount - 1);
            queuedWork = (u8 *)(iGpffff9db0);
            pairCursor = (u8 *)(((FldResourceWork *)queuedWork)->queuedCount * 4);
            pairCursor += (s32)queuedWork;
            (((s32 *)(queuedWork + 0x28))[((FldResourceWork *)queuedWork)->resourceCount]) = (s32)FldRc_CreateResource(((FldResourceWork *)pairCursor)->queuedIds[0].majorId, ((FldResourceWork *)pairCursor)->queuedIds[0].minorId);
            ((FldResourceWork *)iGpffff9db0)->state = 1;
waitFieldResource:
            fieldWaitWork = (u8 *)(iGpffff9db0);
            if (FldResource_IsFileLoaded((((u8 **)(fieldWaitWork + 0x28))[((FldResourceWork *)fieldWaitWork)->resourceCount])) == 0) {
                return 0;
            }
            fieldParseWork = (u8 *)(iGpffff9db0);
            FldResource_ParseChunks((u8 *)((((s8 **)(fieldParseWork + 0x28))[((FldResourceWork *)fieldParseWork)->resourceCount])));
            ((FldResourceWork *)iGpffff9db0)->state = 2;
initializeResources:
            fieldPollWork = (u8 *)(iGpffff9db0);
            if (FldResource_PollLoads((((u8 **)(fieldPollWork + 0x28))[((FldResourceWork *)fieldPollWork)->resourceCount])) == 0) {
                return 0;
            }
            fieldCountWork = (u8 *)(iGpffff9db0);
            ((FldResourceWork *)fieldCountWork)->resourceCount = (s32) (((FldResourceWork *)fieldCountWork)->resourceCount + 1);
            initializedWork = (u8 *)(iGpffff9db0);
            if (((FldResourceWork *)initializedWork)->queuedCount > 0) {
                ((FldResourceWork *)initializedWork)->state = 0;
                return 0;
            }
            if (((FldResourceWork *)initializedWork)->flags & 0x80000000) {
                ((FldResourceWork *)initializedWork)->majorId = (s32) ((FldResource *)(u8 *)((FldResourceWork *)initializedWork)->resources[0])->majorId;
                minorIdWork = (u8 *)(iGpffff9db0);
                ((FldResourceWork *)minorIdWork)->minorId = (s32) ((FldResource *)(u8 *)((FldResourceWork *)minorIdWork)->resources[0])->minorId;
            }
            entryRequestIndex = 0;
            while (entryRequestIndex < ((FldResourceWork *)(entryRequestWork = (u8 *)(iGpffff9db0)))->resourceCount) {
                FldResource_RequestEntryLoads((u8 *)((FldResourceWork *)(entryRequestWork + (entryRequestIndex * 4)))->resources[0]);
                entryRequestIndex += 1;
            }
            ((FldResourceWork *)entryRequestWork)->state = 3;
waitResourceInitialization:
            entryPendingCount = 0;
            entryInstallIndex = 0;
            while (entryInstallIndex < ((FldResourceWork *)(entryInstallWork = (u8 *)(iGpffff9db0)))->resourceCount) {
                if (FldResource_TryInstallEntries((u8 *)((FldResourceWork *)(entryInstallWork + (entryInstallIndex * 4)))->resources[0]) == 0) {
                    entryPendingCount += 1;
                }
                entryInstallIndex += 1;
            }
            if (entryPendingCount != 0) {
                return 0;
            }
            completedSecondaryFile = (u8 *)(iGpffffb204);
            if (completedSecondaryFile != NULL) {
                H_Cdvd_Destroy((struct HCdvd *)(completedSecondaryFile));
                iGpffffb204 = 0;
            }
            textureNames = (s32)(((FldResourceWork *)iGpffff9db0)->textureNames);
            if (textureNames != 0) {
                K_Clump_FreeTextureNameList((u32 *)(void *)(textureNames));
                ((FldResourceWork *)iGpffff9db0)->textureNames = 0;
            }
            ((FldResourceWork *)iGpffff9db0)->state = 4;
loadNpcTables:
            allocatedBytes = (s32)(chkmemGetBytes() - iGpffffb208);
            iGpffffb208 = allocatedBytes;
            if (((FldResourceWork *)iGpffff9db0)->majorId < 0xC8) {
                iGpffffb208 = (s32) (allocatedBytes + 0x32000);
            }
            D_007D24E0[0] = NpcTable_RequestSceneTable();
            D_007D24E8[0] = NpcTable_RequestSecondaryTable();
            ((FldResourceWork *)iGpffff9db0)->state = 5;
waitNpcTables:
            if (NpcTable_InstallSceneTable((u8 *)D_007D24E0[0]) == 0) {
                return 0;
            }
            D_007D24E0[0] = 0;
            if (NpcTable_InstallSecondaryTable((u8 *)D_007D24E8[0]) == 0) {
                return 0;
            }
            D_007D24E8[0] = 0;
            ((FldResourceWork *)iGpffff9db0)->state = 6;
prepareGrid:
            ((FldResourceWork *)iGpffff9db0)->state = 7;
readGrid:
            gridPendingCount = 0;
            if (FldStepLoadHandleIsDone(((FldFrame *)MT_Scene_GetFrameState())->hbnHandle) == 0) {
                gridPendingCount += 1;
            }
            if (gridPendingCount != 0) {
                return 0;
            }
            hbnOpenIndex = 0;
            while (hbnOpenIndex < ((FldResourceWork *)(hbnQueueWork = (u8 *)(iGpffff9db0)))->resourceCount) {
                hbnOpenOffset = hbnOpenIndex * 4;
                if (((FldResource *)((u8 *)((FldResourceWork *)(hbnQueueWork + hbnOpenOffset))->resources[0]))->hbnData == 0) {
                    hbnOpenResource = (u8 *)((u8 *)((FldResourceWork *)(iGpffff9db0 + hbnOpenOffset))->resources[0]);
                    ((FldResource *)((u8 *)((FldResourceWork *)(iGpffff9db0 + hbnOpenOffset))->resources[0]))->hbnFile = (s32)FldHbnOpenData((u16)((FldResource *)hbnOpenResource)->majorId, (u16)((FldResource *)hbnOpenResource)->minorId);
                }
                hbnOpenIndex += 1;
            }
            if (FldMap_IsCurrentInBandB() != 0) {
                gridData = (s32)((s32)((HCdvdRequest *)((FldFrame *)MT_Scene_GetFrameState())->hbnHandle)->data);
                memcpy(((FldFrame *)MT_Scene_GetFrameState())->cells,(const void *)((u8 *)gridData + 4), 0x1800);
                FldStepLoadHandleDestroy(((FldFrame *)MT_Scene_GetFrameState())->hbnHandle);
                for (spawnRow = 0; spawnRow < 0x18; spawnRow++) {
                    spawnColumn = 0;
                    spawnRowOffset = spawnRow << 8;
                    for (; spawnColumn < 0x10; spawnColumn++) {
                        spawnColumnOffset = spawnColumn * 0x10;
                        if ((((FldFrame *)((u8 *)(spawnRowOffset + (s32)MT_Scene_GetFrameState()) + spawnColumnOffset))->cells[0][0].occupied == 1) && (((FldFrame *)((u8 *)(spawnRowOffset + (s32)MT_Scene_GetFrameState()) + spawnColumnOffset))->cells[0][0].type == 6)) {
                            ((FldFrame *)MT_Scene_GetFrameState())->spawnColumn = (u8)spawnColumn;
                            ((FldFrame *)MT_Scene_GetFrameState())->spawnRow = (u8)spawnRow;
                            goto foundSpawnCell;
                        }
                    }
                }
foundSpawnCell:
                for (pickRow = 0; pickRow < 0x18; pickRow++) {
                    pickColumn = 0;
                    pickRowOffset = pickRow << 8;
                    for (; pickColumn < 0x10; pickColumn++) {
                        pickColumnOffset = pickColumn * 0x10;
                        if ((((FldFrame *)((u8 *)(pickRowOffset + (s32)MT_Scene_GetFrameState()) + pickColumnOffset))->cells[0][0].occupied == 1) && ((((FldFrame *)((u8 *)(pickRowOffset + (s32)MT_Scene_GetFrameState()) + pickColumnOffset))->cells[0][0].type == 0xA) || (((FldFrame *)((u8 *)(pickRowOffset + (s32)MT_Scene_GetFrameState()) + pickColumnOffset))->cells[0][0].type == 0xC) || (((FldFrame *)((u8 *)(pickRowOffset + (s32)MT_Scene_GetFrameState()) + pickColumnOffset))->cells[0][0].type == 0xE))) {
                            ((FldFrame *)MT_Scene_GetFrameState())->cellPick[0] = (u8)pickColumn;
                            ((FldFrame *)MT_Scene_GetFrameState())->cellPick[1] = (u8)pickRow;
                            goto foundPickedCell;
                        }
                    }
                }
foundPickedCell:
                gridHbnWork = (u8 *)(iGpffff9db0);
                gridHbnFile = (s32)(FldHbnOpenData((u16)((FldResourceWork *)gridHbnWork)->majorId, (u16)((FldResourceWork *)gridHbnWork)->minorId));
                ((FldFrame *)MT_Scene_GetFrameState())->hbnHandle = (u8 *)gridHbnFile;
            }
            ((FldResourceWork *)iGpffff9db0)->state = 8;
readHbnResources:
            if (FldMap_IsCurrentInBandB() != 0) {
                hbnData = NULL;
                bandHbnIndex = 0;
                while (bandHbnIndex < ((FldResourceWork *)iGpffff9db0)->resourceCount) {
                    bandHbnResource = (u8 *)iGpffff9db0;
                    bandHbnOffset = bandHbnIndex * 4;
                    bandHbnResource = (u8 *)((u8 *)((FldResourceWork *)(bandHbnResource + bandHbnOffset))->resources[0]);
                    if (FldHbnReadData((u8 *)(((FldResource *)bandHbnResource)->hbnFile),(u16 **)&((FldResource *)bandHbnResource)->hbnData, (u16)((FldResource *)bandHbnResource)->majorId, (u16)((FldResource *)bandHbnResource)->minorId) == 0) {
                        return 0;
                    }
                    ((FldResource *)((u8 *)((FldResourceWork *)(iGpffff9db0 + bandHbnOffset))->resources[0]))->hbnFile = 0;
                    bandHbnIndex += 1;
                }
                bandLightIndex = 0;
                while (bandLightIndex < ((FldResourceWork *)(lightWork = (u8 *)(iGpffff9db0)))->resourceCount) {
                    FldHbnSpawnLights((u8 *)((s8 *)((FldResource *)((u8 *)((FldResourceWork *)(lightWork + (bandLightIndex * 4)))->resources[0]))->hbnDataPtr), 0);
                    bandLightIndex += 1;
                }
                if (FldHbnReadData(((FldFrame *)MT_Scene_GetFrameState())->hbnHandle,&hbnData, (u16)((FldResourceWork *)lightWork)->majorId, (u16)((FldResourceWork *)lightWork)->minorId) == 0) {
                    return 0;
                }
                if ((hbnEntry = (u8 *)hbnData) != NULL) {
                    FldHbnSpawnLights(hbnEntry, 1);
                    jtbl_008873EC[0](hbnData);
                    ((FldFrame *)MT_Scene_GetFrameState())->hbnHandle = 0;
                }
                goto publishResources;
            }
            ordinaryHbnIndex = 0;
            while (ordinaryHbnIndex < ((FldResourceWork *)iGpffff9db0)->resourceCount) {
                ordinaryHbnResource = (u8 *)iGpffff9db0;
                ordinaryHbnOffset = ordinaryHbnIndex * 4;
                ordinaryHbnResource = (u8 *)((u8 *)((FldResourceWork *)(ordinaryHbnResource + ordinaryHbnOffset))->resources[0]);
                if (FldHbnReadData((u8 *)(((FldResource *)ordinaryHbnResource)->hbnFile),(u16 **)&((FldResource *)ordinaryHbnResource)->hbnData, (u16)((FldResource *)ordinaryHbnResource)->majorId, (u16)((FldResource *)ordinaryHbnResource)->minorId) == 0) {
                    return 0;
                }
                ((FldResource *)((u8 *)((FldResourceWork *)(iGpffff9db0 + ordinaryHbnOffset))->resources[0]))->hbnFile = 0;
                ordinaryHbnIndex += 1;
            }
            ordinaryLightIndex = 0;
            while (ordinaryLightIndex < ((FldResourceWork *)(ordinaryLightWork = (u8 *)(iGpffff9db0)))->resourceCount) {
                FldHbnSpawnLights((u8 *)((s8 *)((FldResource *)((u8 *)((FldResourceWork *)(ordinaryLightWork + (ordinaryLightIndex * 4)))->resources[0]))->hbnDataPtr), 0);
                ordinaryLightIndex += 1;
            }
publishResources:
            if (FldMap_IsCurrentInBandA() == 1) {
                ordinaryPublishIndex = 0;
                ordinaryPublishWork = (u8 *)(iGpffff9db0);
                ordinaryDestination = (u8 *)D_007E8060;
                ordinaryIndexTable = (u8 *)D_005F05B8;
                ordinaryCountTable = (u8 *)D_005F0590;
                while (ordinaryPreset = ((FldResourcePresetIndex *)(ordinaryIndexTable + ((FldResourceWork *)ordinaryPublishWork)->majorId - 0x28))->preset,
                       ordinaryPublishIndex < ((FldResourcePreset *)ordinaryCountTable)[ordinaryPreset].ordinaryCount) {
                    ordinaryPublishOffset = ordinaryPublishIndex * 4;
                    ordinaryResource = ((FldResourceWork *)(ordinaryPublishWork + ordinaryPublishOffset))->resources[0];
                    ordinaryResourceSlot = (s32 *)(ordinaryDestination + ordinaryPublishOffset);
                    *ordinaryResourceSlot = ordinaryResource;
                    ordinaryPublishIndex += 1;
                }
                if (fldStepRestoreBoard(FldStepIndex()) == 0) {
                    FldBoardGenerate(((FldResourceWork *)iGpffff9db0)->majorId - 0x28, ((FldFrame *)MT_Scene_GetFrameState())->boardParam, 1);
                    fldStepSaveBoard(FldStepIndex());
                }
                FldCellCreateGrid();
                FldStepRefreshBandResVisibility();
            } else if (FldMap_IsCurrentInBandB() != 0) {
                specialPublishIndex = 0;
                specialPublishWork = (u8 *)(iGpffff9db0);
                specialDestination = (u8 *)D_007E8060;
                specialIndexTable = (u8 *)D_005F05B8;
                specialCountTable = (u8 *)D_005F0590;
                while (specialPreset = ((FldResourcePresetIndex *)(specialIndexTable + ((FldResourceWork *)specialPublishWork)->majorId - 0x3C))->preset,
                       specialPublishIndex < ((FldResourcePreset *)(specialCountTable + specialPreset * 0xC))->specialCount) {
                    specialPublishOffset = specialPublishIndex * 4;
                    specialResource = ((FldResourceWork *)(specialPublishWork + specialPublishOffset))->resources[0];
                    specialResourceSlot = (s32 *)(specialDestination + specialPublishOffset);
                    *specialResourceSlot = specialResource;
                    specialPublishIndex += 1;
                }
                if (fldStepRestoreBoard(FldStepIndex()) == 0) {
                    fldStepSaveBoard(FldStepIndex());
                }
                FldCellCreateGrid();
                FldStepRefreshBandResVisibility();
            } else {
                MT_Scene_CreateFldRes(0, (s32)((FldResourceWork *)iGpffff9db0)->resources[0]);
                modelFrameIndex = 0;
                while (modelFrameIndex < (u32) ((FldResource *)(modelFrameResource = (u8 *)((u8 *)((FldResourceWork *)iGpffff9db0)->resources[0])))->entryCount) {
                    modelFrameOffset = modelFrameIndex * 0x18;
                    frameMatrix = (u8 *)(func_003e9700((RwFrame *)((FldResource *)(modelFrameResource + modelFrameOffset))->entries[0].frame));
                    frameKind = (((FldResource *)((u8 *)((FldResourceWork *)iGpffff9db0)->resources[0] + modelFrameOffset))->entries[0].type);
                    if ((frameKind == 0) || (frameKind == 2)) {
                        modelEntryCursor = (u8 *)((FldResourceWork *)iGpffff9db0)->resources[0];
                        modelEntryCursor += modelFrameIndex * 0x18;
                        modelId = (s32)(MT_Scene_CreateModelFldRes(((FldResource *)modelEntryCursor)->entries[0].id, ((FldResource *)modelEntryCursor)->entries[0].model) & 0xFFFF);
                        if (modelId == 0) {
                            kAssertFail((const char *)D_005EFC80, 0x297);
                        }
                        angles.x = KDraw_MatrixPitchDeg((const struct RwMatrix *)(frameMatrix));
                        angles.y = KDraw_MatrixYawDeg((const struct RwMatrix *)(frameMatrix));
                        angles.z = KDraw_MatrixRollDeg((const struct RwMatrix *)(frameMatrix));
                        MT_Scene_SetResPlacement(modelId, frameMatrix + 0x30, (u8 *)&angles);
                        mipmapWork = (u8 *)(iGpffff9db0);
                        if ((((FldResourceWork *)mipmapWork)->majorId != 0x14) || (((FldResourceWork *)mipmapWork)->minorId != 1)) {
                            modelClump = (s32)(mdlGetClump((void *)((FldResource *)((u8 *)((FldResourceWork *)iGpffff9db0)->resources[0] + modelFrameOffset))->entries[0].model));
                            if (FldRcClumpSetMipmapTex((u8 *)(modelClump), func_003ef650(func_003ef6d0(), D_005EFCB0)) == 1) {
                                sceneModelResource = (u8 *)(MT_Scene_GetRes(modelId));
                                ((ResrcRecord *)sceneModelResource)->unk28 = (s32) (((ResrcRecord *)sceneModelResource)->unk28 | 0x01000000);
                            }
                        }
                        if (((FldResource *)((u8 *)((FldResourceWork *)iGpffff9db0)->resources[0] + modelFrameOffset))->entries[0].flags & 2) {
                            sceneModelResource = (u8 *)(MT_Scene_GetRes(modelId));
                            ((ResrcRecord *)sceneModelResource)->value150 = 1;
                        }
                        ((FldResource *)((u8 *)((FldResourceWork *)iGpffff9db0)->resources[0] + modelFrameOffset))->entries[0].model = 0;
                    }
                    modelFrameIndex += 1;
                }
                effectFrameIndex = 0;
                while (effectFrameIndex < *(frameCount = &((FldResource *)(effectCountResource = (u8 *)((u8 *)((FldResourceWork *)iGpffff9db0)->resources[0])))->entryCount)) {
                    effectFrameOffset = effectFrameIndex * 0x18;
                    func_003e9700((RwFrame *)((FldResource *)(effectCountResource + effectFrameOffset))->entries[0].frame);
                    effectFrameResource = (u8 *)((u8 *)((FldResourceWork *)iGpffff9db0)->resources[0]);
                    if (((FldResource *)(effectFrameResource + effectFrameOffset))->entries[0].type == 1) {
                        effectEntryCursor = (u8 *)(effectFrameResource + (effectFrameIndex * 0x18));
                        effectId = (s32)(MT_Scene_CreateRes11(((FldResource *)effectEntryCursor)->entries[0].id, ((FldResource *)effectEntryCursor)->entries[0].effect) & 0xFFFF);
                        if (effectId == 0) {
                            kAssertFail((const char *)D_005EFC80, 0x2C7);
                        }
                        ((FldResource *)((u8 *)((FldResourceWork *)iGpffff9db0)->resources[0] + effectFrameOffset))->entries[0].effect = 0;
                        sceneEffectResource = (u8 *)(MT_Scene_GetRes(effectId));
                        ((ResrcRecord *)sceneEffectResource)->unk28 = (s32) (((ResrcRecord *)sceneEffectResource)->unk28 | 2);
                    }
                    effectFrameIndex += 1;
                }
                *frameCount = 0U;
                resrcMngResetRenderSlots();
                {
                    s32 enable = 1;

                    resrcMngSetDrawEnabled(enable, enable);
                }
            }
            ((FldResourceWork *)iGpffff9db0)->environmentFile = FldEnvOpenFile(((FldResourceWork *)iGpffff9db0)->environmentId);
            if (((FldResourceWork *)iGpffff9db0)->majorId >= 0xC8) {
                func_003e8180((void *)(u32)kwlnGetCamera(), 100.0f);
            }
            if (((FldResourceWork *)iGpffff9db0)->majorId < 0xC8) {
                func_003e8180((void *)(u32)kwlnGetCamera(), 100.0f);
            }
            environmentOpenWork = (u8 *)(iGpffff9db0);
            if (((FldResourceWork *)environmentOpenWork)->environmentFile == 0) {
                ((FldResourceWork *)iGpffff9db0)->environmentFile = FldCamOpenFile();
                cameraOpenWork = (u8 *)(iGpffff9db0);
                if (((FldResourceWork *)cameraOpenWork)->environmentFile != 0) {
                    ((FldResourceWork *)cameraOpenWork)->state = 0xA;
                } else {
                    ((FldResourceWork *)cameraOpenWork)->state = 0xB;
                }
                goto pending;
            }
            ((FldResourceWork *)environmentOpenWork)->state = 9;
waitEnvironment:
            environmentWork = (u8 *)(iGpffff9db0);
            if (FldEnvironmentLoad((u8 *)(((FldResourceWork *)environmentWork)->environmentFile), ((FldResourceWork *)environmentWork)->environmentId) != 0) {
                ((FldResourceWork *)iGpffff9db0)->environmentFile = FldCamOpenFile();
                cameraReadWork = (u8 *)(iGpffff9db0);
                if (((FldResourceWork *)cameraReadWork)->environmentFile != 0) {
                    ((FldResourceWork *)cameraReadWork)->state = 0xA;
                } else {
                    ((FldResourceWork *)cameraReadWork)->state = 0xB;
                    goto pending;
                }
            } else {
                return 0;
            }
readCamera:
            if (FldCamReadRecord((u8 *)(((FldResourceWork *)iGpffff9db0)->environmentFile), (u8 *)&cameraMatrix, (u8 *)&secondaryCameraMatrix, &fieldOfView, &cameraKind, (u8 *)&cameraPosition, &cameraValue60, &cameraValue64, (s32 *)cameraEntries, (s32 *)cameraEntryPositions) != 0) {
                MT_Scene_CreateCameraRes(0, cameraKind, fieldOfView, (u8 *)&cameraMatrix, (u8 *)&secondaryCameraMatrix, (u8 *)&cameraPosition, cameraValue60, cameraValue64, cameraEntries, cameraEntryPositions);
                ((FldResourceWork *)iGpffff9db0)->state = 0xB;
                goto pending;
            }
            return 0;
loadParts:
        if (FldMap_IsCurrentInBandB() == 1) {
            primaryOpenWork = (u8 *)(iGpffff9db0);
            ((FldResource *)(u8 *)((FldResourceWork *)iGpffff9db0)->resources[0])->fbnFile = (s32)FldFbnOpenData((u16)((FldResourceWork *)primaryOpenWork)->majorId, (u16)((FldResourceWork *)primaryOpenWork)->minorId, ((FldResourceWork *)primaryOpenWork)->variant);
        } else {
            partOpenIndex = 0;
            while (partOpenIndex < ((FldResourceWork *)iGpffff9db0)->resourceCount) {
                partOpenWork = (u8 *)(iGpffff9db0);
                partOpenOffset = partOpenIndex * 4;
                partOpenResource = (u8 *)((u8 *)((FldResourceWork *)(partOpenWork + partOpenOffset))->resources[0]);
                ((FldResource *)((u8 *)((FldResourceWork *)(iGpffff9db0 + partOpenOffset))->resources[0]))->fbnFile = (s32)FldFbnOpenData((u16)((FldResource *)partOpenResource)->majorId, (u16)((FldResource *)partOpenResource)->minorId, ((FldResourceWork *)partOpenWork)->variant);
                partOpenIndex += 1;
            }
        }
        ((FldResourceWork *)iGpffff9db0)->state = 0xC;
        /* fallthrough */
readParts:
        partReadPendingCount = 0;
        initialPrimary = FldMap_IsCurrentInBandB();
        if (initialPrimary == 1) {
            initialPartWork = (FldPartReadWork *)iGpffff9db0;
            initialPrimary = (uintptr_t)initialPartWork->primaryResource;
            if (FldFbnReadTable(((FldResourceFbn *)initialPrimary)->file,
                             &((FldResourceFbn *)initialPrimary)->data,
                             (u16)initialPartWork->majorId,
                             (u16)initialPartWork->minorId,
                             initialPartWork->variant) == 0) {
                partReadPendingCount += 1;
            }
        } else {
            partReadIndex = 0;
            while (partReadIndex < ((FldResourceWork *)iGpffff9db0)->resourceCount) {
                partReadWork = (u8 *)(iGpffff9db0);
                partReadResource = (u8 *)((u8 *)((FldResourceWork *)(partReadWork + (partReadIndex * 4)))->resources[0]);
                if (FldFbnReadTable((u8 *)(((FldResource *)partReadResource)->fbnFile), (u8 **)&((FldResource *)partReadResource)->fbnData, (u16)((FldResource *)partReadResource)->majorId, (u16)((FldResource *)partReadResource)->minorId, ((FldResourceWork *)partReadWork)->variant) == 0) {
                    partReadPendingCount += 1;
                }
                partReadIndex += 1;
            }
        }
        if (partReadPendingCount != 0) {
            return 0;
        }
        ((FldResourceWork *)iGpffff9db0)->state = 0xD;
waitParts:
        partApplyPendingCount = 0;
        partApplyIndex = 0;
        while (partApplyIndex < ((FldResourceWork *)(partApplyWork = (u8 *)(iGpffff9db0)))->resourceCount) {
            partApplyResource = (u8 *)iGpffff9db0;
            partApplyOffset = partApplyIndex * 4;
            partApplyResource = (u8 *)((u8 *)((FldResourceWork *)(partApplyResource + partApplyOffset))->resources[0]);
            if (FldFbnApplyTable((u8 *)(((FldResource *)partApplyResource)->fbnFile),(u8 *)(((FldResource *)partApplyResource)->fbnDataWord)) == 0) {
                partApplyPendingCount += 1;
            } else {
                ((FldResource *)((u8 *)((FldResourceWork *)(iGpffff9db0 + partApplyOffset))->resources[0]))->fbnFile = 0;
            }
            partApplyIndex += 1;
        }
        if (partApplyPendingCount != 0) {
            return 0;
        }
        ((FldResourceWork *)partApplyWork)->state = 0x3E7;
        goto pending;
reloadParts:
        modelResource = (u8 *)(MT_Scene_GetResListHead(3));
        effectResource = (u8 *)(MT_Scene_GetResListHead(8));
        if (fldResourceIsReady((u8 *)iGpffffb200) != 0) {
            while (modelResource != NULL) {
                nextModelResource = (u8 *)((u8 *)((ResrcRecord *)modelResource)->next);
                MT_Scene_DestroyRes((u16)((FldResource *)modelResource)->flags);
                modelResource = (u8 *)(nextModelResource);
            }
            while (effectResource != NULL) {
                nextEffectResource = (u8 *)((u8 *)((ResrcRecord *)effectResource)->next);
                MT_Scene_DestroyRes((u16)((FldResource *)effectResource)->flags);
                effectResource = (u8 *)(nextEffectResource);
            }
            if (FldMap_IsCurrentInBandB() == 1) {
                primaryReloadWork = (u8 *)(iGpffff9db0);
                ((FldResource *)(u8 *)((FldResourceWork *)iGpffff9db0)->resources[0])->fbnFile = (s32)FldFbnOpenData((u16)((FldResourceWork *)primaryReloadWork)->majorId, (u16)((FldResourceWork *)primaryReloadWork)->minorId, ((FldResourceWork *)primaryReloadWork)->variant);
            } else {
                partReloadIndex = 0;
                while (partReloadIndex < ((FldResourceWork *)iGpffff9db0)->resourceCount) {
                    partReloadWork = (u8 *)(iGpffff9db0);
                    partReloadOffset = partReloadIndex * 4;
                    partReloadResource = (u8 *)((u8 *)((FldResourceWork *)(partReloadWork + partReloadOffset))->resources[0]);
                    ((FldResource *)((u8 *)((FldResourceWork *)(iGpffff9db0 + partReloadOffset))->resources[0]))->fbnFile = (s32)FldFbnOpenData((u16)((FldResource *)partReloadResource)->majorId, (u16)((FldResource *)partReloadResource)->minorId, ((FldResourceWork *)partReloadWork)->variant);
                    partReloadIndex += 1;
                }
            }
            ((FldResourceWork *)iGpffff9db0)->state = 0x1F;
readReloadedParts:
            reloadedReadPendingCount = 0;
            reloadedPrimary = FldMap_IsCurrentInBandB();
            if (reloadedPrimary == 1) {
                reloadedPartWork = (FldPartReadWork *)iGpffff9db0;
                reloadedPrimary = (uintptr_t)reloadedPartWork->primaryResource;
                if (FldFbnReadTable(((FldResourceFbn *)reloadedPrimary)->file,
                                 &((FldResourceFbn *)reloadedPrimary)->data,
                                 (u16)reloadedPartWork->majorId,
                                 (u16)reloadedPartWork->minorId,
                                 reloadedPartWork->variant) == 0) {
                    reloadedReadPendingCount += 1;
                }
            } else {
                reloadedReadIndex = 0;
                while (reloadedReadIndex < ((FldResourceWork *)iGpffff9db0)->resourceCount) {
                    reloadedReadWork = (u8 *)(iGpffff9db0);
                    reloadedReadResource = (u8 *)((u8 *)((FldResourceWork *)(reloadedReadWork + (reloadedReadIndex * 4)))->resources[0]);
                    if (FldFbnReadTable((u8 *)(((FldResource *)reloadedReadResource)->fbnFile), (u8 **)&((FldResource *)reloadedReadResource)->fbnData, (u16)((FldResource *)reloadedReadResource)->majorId, (u16)((FldResource *)reloadedReadResource)->minorId, ((FldResourceWork *)reloadedReadWork)->variant) == 0) {
                        reloadedReadPendingCount += 1;
                    }
                    reloadedReadIndex += 1;
                }
            }
            if (reloadedReadPendingCount != 0) {
                return 0;
            }
            ((FldResourceWork *)iGpffff9db0)->state = 0x20;
waitReloadedParts:
            reloadedApplyPendingCount = 0;
            if (FldMap_IsCurrentInBandB() == 1) {
                primaryApplyResource = (u8 *)((u8 *)((FldResourceWork *)iGpffff9db0)->resources[0]);
                if (FldFbnApplyTable((u8 *)(((FldResource *)primaryApplyResource)->fbnFile),(u8 *)(((FldResource *)primaryApplyResource)->fbnDataWord)) == 0) {
                    reloadedApplyPendingCount += 1;
                } else {
                    ((FldResource *)(u8 *)((FldResourceWork *)iGpffff9db0)->resources[0])->fbnFile = 0;
                }
            } else {
                reloadedApplyIndex = 0;
                while (reloadedApplyIndex < ((FldResourceWork *)iGpffff9db0)->resourceCount) {
                    reloadedApplyResource = (u8 *)iGpffff9db0;
                    reloadedApplyOffset = reloadedApplyIndex * 4;
                    reloadedApplyResource = (u8 *)((u8 *)((FldResourceWork *)(reloadedApplyResource + reloadedApplyOffset))->resources[0]);
                    if (FldFbnApplyTable((u8 *)(((FldResource *)reloadedApplyResource)->fbnFile),(u8 *)(((FldResource *)reloadedApplyResource)->fbnDataWord)) == 0) {
                        reloadedApplyPendingCount += 1;
                    } else {
                        ((FldResource *)((u8 *)((FldResourceWork *)(iGpffff9db0 + reloadedApplyOffset))->resources[0]))->fbnFile = 0;
                    }
                    reloadedApplyIndex += 1;
                }
            }
            if (reloadedApplyPendingCount != 0) {
                return 0;
            }
            reloadedApplyWork = (u8 *)(iGpffff9db0);
            if (((FldResourceWork *)reloadedApplyWork)->flags & 4) {
                ((FldResourceWork *)reloadedApplyWork)->state = 0x28;
            } else {
                ((FldResourceWork *)reloadedApplyWork)->state = 0x3E7;
                goto pending;
            }
loadEnvironment:
            if (fldResourceIsReady((u8 *)iGpffffb200) == 0) {
                goto pending;
            }
            ((FldResourceWork *)iGpffff9db0)->environmentFile = FldEnvOpenFile(((FldResourceWork *)iGpffff9db0)->environmentId);
            ((FldResourceWork *)iGpffff9db0)->state = 0x29;
waitReloadedEnvironment:
            environmentReloadWork = (u8 *)(iGpffff9db0);
            if (FldEnvironmentLoad((u8 *)(((FldResourceWork *)environmentReloadWork)->environmentFile), ((FldResourceWork *)environmentReloadWork)->environmentId) != 0) {
                ((FldResourceWork *)iGpffff9db0)->state = 0x3E7;
                goto pending;
            }
            return 0;
        }
        goto pending;
completed:
        primaryFile = (u8 *)(iGpffffb200);
        if (primaryFile != NULL) {
            H_Cdvd_Destroy((struct HCdvd *)(primaryFile));
            iGpffffb200 = 0;
        }
        return 1;
pending:
    return 0;
}
#pragma pop
/* measured: retail hoists the slash-search loop constant out of the loop. */
#pragma push

/* Allocate a resource and load state, parse fNNN_NNN IDs, and request its directory. */
// FUN_00150970
/* measured: retail's loop shape needs loop-invariant hoisting turned on for this function. */
#pragma opt_loop_invariants on
u8 *FldResource_Create(char *path)
{
    FldResource *fieldResource;
    u32 base;
    u8 *resource;
    u8 *work;
    s32 valid = 1;
    struct {
        char token[4];
        char pad[4];
    } local;

    chkmemAllocSiteTag(D_005EFC80, 0x460);
    base = (u32)D_008873F4;
    resource = ((u8 *(*)(s32, s32, s32))((FldResource *)base)->flags)(valid, 0xAB0, 0x40000);
    fieldResource = (FldResource *)resource;
    if (resource == NULL) {
        return resource;
    }
    chkmemAllocSiteTag(D_005EFC80, 0x462);
    work = ((u8 *(*)(s32, s32, s32))((FldResource *)base)->flags)(valid, 0x12C, 0x40000);
    fieldResource->loadWork = work;
    if (work == NULL) {
        jtbl_008873EC[0](resource);
        return NULL;
    }
    strcpy((char *)work, path);
    while (*path != '\0') {
        path++;
    }
    for (; *path != '/'; path--) {
    }
    if (path[1] == 'f') {
        if ((D_00754D88[(s8)path[2]] & 4) == 0) {
            valid = 0;
        }
        if ((D_00754D88[(s8)path[3]] & 4) == 0) {
            valid = 0;
        }
        if ((D_00754D88[(s8)path[4]] & 4) == 0) {
            valid = 0;
        }
        if (path[5] != '_') {
            valid = 0;
        }
        if ((D_00754D88[(s8)path[6]] & 4) == 0) {
            valid = 0;
        }
        if ((D_00754D88[(s8)path[7]] & 4) == 0) {
            valid = 0;
        }
        if ((D_00754D88[(s8)path[8]] & 4) == 0) {
            valid = 0;
        }
    } else {
        valid = 0;
    }
    if (valid) {
        local.token[0] = path[2];
        local.token[1] = path[3];
        local.token[2] = path[4];
        local.token[3] = '\0';
        ((FldResource *)resource)->majorId = (u16)atoi(local.token);
        local.token[0] = path[6];
        local.token[1] = path[7];
        local.token[2] = path[8];
        local.token[3] = '\0';
        ((FldResource *)resource)->minorId = (u16)atoi(local.token);
    } else {
        ((FldResource *)resource)->majorId = -1;
        ((FldResource *)resource)->minorId = -1;
    }
    if (iGpffffb204 == 0) {
        func_00440b68((const char *)&iGpffff9df0, (const char *)D_005EFC80, 0x4A5);
        ((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->directory =
            (s32)H_Cdvd_AcquireDirectory((u8 *)((char *)(fieldResource->loadWork)), 0);
    } else {
        ((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->directory = 1;
    }
    return resource;
}
#pragma pop

/* Poll the resource directory; shared secondary-directory resources are already available. */
/* The load-state directory handle retains the pointer/integer transport used by the CDVD ABI. */
// FUN_00150C80
s32 FldResource_IsFileLoaded(u8 *resource)
{
    u8 *file;

    file = (u8 *)((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->directory;
    if (file == NULL) {
        return 1;
    }
    if (iGpffffb204 == 0) {
        return (s32)H_Cdvd_IsFileLoaded((struct HCdvd *)((s32)file)) != 0;
    }
    return 1;
}

/* The stream descriptors and full chunk header are real helper storage; resource snapshots stay on
 * their retail side of the asynchronous callbacks. Dispatch world, clump, texture and animation
 * chunks to asynchronous readers. */
// FUN_00150CE0
void FldResource_ParseChunks(u8 *resource)
{
    FldResource *fieldResource = (FldResource *)resource;
    s32 size;
    s32 memory[2]; /* RwMemory: start, length. */
    s32 chunkMemory[2];
    u32 chunk[5]; /* RwChunkHeaderInfo, including the unsigned byte length. */
    s32 data;
    s32 callbackHandle;
    s32 streamHandle;
    s32 child;
    u8 *destination;

    data = H_Cdvd_LookupRequest((s32)fieldResource->loadWork, &size);
    memory[0] = data;
    memory[1] = size;
    if (data != 0) {
        streamHandle = func_003e2f60(3, 1, &memory[0]);
        if (streamHandle != 0) {
            while (func_003df3c0(streamHandle, (s32 *)chunk) != 0) {
                switch (chunk[0]) {
                case 11:
                    if (((FldResourceLoadWork *)(fieldResource->loadWork +
                                 (s32)((FldResourceLoadWork *)fieldResource->loadWork)->worldCount * 4))->worldReaders[0] == 0) {
                        chunkMemory[0] = memory[0] + MEMBER(s32, (u8 *)streamHandle, struct RwStream, memory.position);
                    }
                    chunkMemory[1] = memory[1];
                    child = func_003e2f60(3, 1, &chunkMemory[0]);
                    destination = fieldResource->loadWork;
                    child = (s32)filerEnqueueRequest(1, 0, 0, 0, child, 0, 0, 0, 0, 0);
                    ((FldResourceLoadWork *)(destination + (s32)((FldResourceLoadWork *)destination)->worldCount * 4))->worldReaders[0] = child;
                    func_003e2ce0(streamHandle, chunk[1]);
                    ((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->worldCount =
                        ((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->worldCount + 1;
                    break;
                case 16:
                    chunkMemory[0] = memory[0] + MEMBER(s32, (u8 *)streamHandle, struct RwStream, memory.position);
                    chunkMemory[1] = memory[1];
                    child = func_003e2f60(3, 1, &chunkMemory[0]);
                    destination = fieldResource->loadWork;
                    child = (s32)filerEnqueueRequest(2, 0, 0, 0, child, 0, 0, 0, 0, 0);
                    ((FldResourceLoadWork *)(destination + (s32)((FldResourceLoadWork *)destination)->clumpCount * 4))->clumpReaders[0] = child;
                    func_003e2ce0(streamHandle, chunk[1]);
                    ((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->clumpCount =
                        ((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->clumpCount + 1;
                    break;
                case 35:
                    callbackHandle = func_003dc370((void *)streamHandle);
                    func_003ef260((const struct RwTexDictionary *)(u32)callbackHandle, K_Clump_AppendTextureName,
                                  (u8 *)&((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->textureNames);
                    func_003ef1b0(callbackHandle);
                    break;
                case 22:
                    chunkMemory[0] = memory[0] + MEMBER(s32, (u8 *)streamHandle, struct RwStream, memory.position);
                    chunkMemory[1] = memory[1];
                    child = (s32)filerEnqueueRequest(8, 0, 0, 0, func_003e2f60(3, 1, &chunkMemory[0]), 0, 0, 0, 0, 0);
                    ((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->textureReader = child;
                    func_003e2ce0(streamHandle, chunk[1]);
                    break;
                case 12:
                    chunkMemory[0] = memory[0] + MEMBER(s32, (u8 *)streamHandle, struct RwStream, memory.position);
                    chunkMemory[1] = memory[1];
                    child = (s32)filerEnqueueRequest(0xB, 0, 0, 0, func_003e2f60(3, 1, &chunkMemory[0]), 0, 0, 0, 0, 0);
                    ((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->animationReader = child;
                    func_003e2ce0(streamHandle, chunk[1]);
                    break;
                default:
                    func_003e2ce0(streamHandle, chunk[1]);
                    break;
                }
            }
            if (streamHandle != 0) {
                func_003e2e40(streamHandle, 0);
            }
        } else {
            if (fieldResource->loadWork != NULL) {
                H_Cdvd_Destroy((struct HCdvd *)((u8 *)((FldResourceLoadWork *)fieldResource->loadWork)->directory));
                jtbl_008873EC[0](((FldResource *)resource)->loadWork);
            }
            if (resource != NULL) {
                jtbl_008873EC[0](resource);
            }
        }
    }
}

/* Install completed chunk readers and return one after every pending reader is consumed. */
// FUN_001510C0
s32 FldResource_PollLoads(u8 *resource)
{
    FldResource *fieldResource = (FldResource *)resource;
    s32 stream;
    s32 status;
    s32 pendingCount;
    u32 worldIndex;
    s32 dictionary;
    u8 *world;
    u8 *clump;
    u32 clumpIndex;

    pendingCount = 0;
    if (fieldResource->loadWork == NULL) {
        return 1;
    }
    if (((FldResourceLoadWork *)fieldResource->loadWork)->textureReader != 0) {
        if (((FldResourceLoadWork *)fieldResource->loadWork)->textureNames != 0) {
            kAssertFail((const char *)D_005EFC80, 0x56C);
        }
        dictionary = (s32)filerTakeCompletedRequest((u8 *)(((FldResourceLoadWork *)fieldResource->loadWork)->textureReader), &status, &stream);
        if (status == 1) {
            func_003ef260((const struct RwTexDictionary *)(u32)dictionary, K_Clump_AppendTextureName, (u8 *)&((FldResourceLoadWork *)fieldResource->loadWork)->textureNames);
            func_003ef1b0(dictionary);
            ((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->textureReader = 0;
            if (stream != 0) {
                func_003e2e40(stream, 0);
            }
        } else {
            pendingCount += 1;
        }
    }
    for (worldIndex = 0; worldIndex < ((FldResourceLoadWork *)fieldResource->loadWork)->worldCount; worldIndex++) {
        if (((FldResourceLoadWork *)(fieldResource->loadWork + worldIndex * 4))->worldReaders[0] != 0) {
            world = filerTakeCompletedRequest((u8 *)(((FldResourceLoadWork *)(fieldResource->loadWork + worldIndex * 4))->worldReaders[0]), &status, &stream);
            if (status == 1) {
                if (world == NULL) {
                    kAssertFail((const char *)D_005EFC80, 0x588);
                }
                if (K_Clump_GeometryHasMatUsrData(world, (const char *)D_005EFCE0) != 0) {
                    ((FldResource *)resource)->alternateObject = (s32)world;
                } else if (K_Clump_GeometryHasMatUsrData(world, (const char *)D_005EFD00) != 0) {
                    ((FldResource *)resource)->secondaryObject = (s32)world;
                } else if (fieldResource->primaryDrawObject == 0) {
                    ((FldResource *)resource)->primaryDrawObject = (s32)world;
                    func_003db550(world, (void *)(u32)kwlnGetCamera());
                } else {
                    ((FldResource *)resource)->primaryObject = (s32)world;
                }
                ((FldResourceLoadWork *)(((FldResource *)resource)->loadWork + worldIndex * 4))->worldReaders[0] = 0;
                ((FldResource *)resource)->flags = ((FldResource *)resource)->flags | 1;
                if (stream != 0) {
                    func_003e2e40(stream, 0);
                }
            } else {
                pendingCount += 1;
            }
        }
    }
    for (clumpIndex = 0; clumpIndex < ((FldResourceLoadWork *)fieldResource->loadWork)->clumpCount; clumpIndex++) {
        if (((FldResourceLoadWork *)(fieldResource->loadWork + clumpIndex * 4))->clumpReaders[0] != 0) {
            clump = filerTakeCompletedRequest((u8 *)(((FldResourceLoadWork *)(fieldResource->loadWork + clumpIndex * 4))->clumpReaders[0]), &status, &stream);
            if (status == 1) {
                if (clump == NULL) {
                    kAssertFail((const char *)D_005EFC80, 0x5B4);
                }
                if (K_Clump_ClumpHasMatUsrData((void *)(clump), (const char *)(D_005EFCE0)) != 0) {
                    ((FldResource *)resource)->alternateObject = (s32)clump;
                } else if (K_Clump_ClumpHasMatUsrData((void *)(clump), (const char *)(D_005EFD00)) != 0) {
                    ((FldResource *)resource)->secondaryObject = (s32)clump;
                } else if (!(((FldResource *)resource)->flags & 1) && fieldResource->primaryObject == 0) {
                    ((FldResource *)resource)->primaryObject = (s32)clump;
                    ((FldResource *)resource)->primaryDrawObjectPtr = sdkClumpCreateBuckets(clump);
                } else {
                    ((FldResource *)(resource + (s32)(fieldResource->clumpCount) * 4))->clumps[0] = (s32)clump;
                    ((FldResource *)(resource + (s32)(fieldResource->clumpCount) * 4))->drawObjectPointers[0] = sdkClumpCreateBuckets(clump);
                    ((FldResource *)resource)->clumpCount = (s32)((FldResource *)resource)->clumpCount + 1;
                }
                ((FldResourceLoadWork *)(((FldResource *)resource)->loadWork + clumpIndex * 4))->clumpReaders[0] = 0;
                if (stream != 0) {
                    func_003e2e40(stream, 0);
                }
            } else {
                pendingCount += 1;
            }
        }
    }
    if (((FldResourceLoadWork *)fieldResource->loadWork)->animationReader != 0) {
        fieldResource->animation = (s32)filerTakeCompletedRequest((u8 *)(((FldResourceLoadWork *)fieldResource->loadWork)->animationReader), &status, &stream);
        if (status == 1) {
            if (stream != 0) {
                func_003e2e40(stream, 0);
            }
            if (((FldResource *)resource)->animation == 0) {
                kAssertFail((const char *)D_005EFC80, 0x5D9);
            }
            ((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->animationReader = 0;
        } else {
            pendingCount += 1;
        }
    }
    if (pendingCount == 0) {
        if (fieldResource->primaryObject == 0) {
            ((FldResource *)resource)->flags = ((FldResource *)resource)->flags | 0x10000000;
            ((FldResource *)resource)->primaryObject = ((FldResource *)resource)->primaryDrawObject;
        }
        if (!(((FldResource *)resource)->flags & 1) && (s32)((FldResource *)resource)->clumpCount == 0) {
            ((FldResource *)resource)->flags = ((FldResource *)resource)->flags | 0x10000000;
        }
        if (iGpffffb204 == 0) {
            H_Cdvd_Destroy((struct HCdvd *)((u8 *)((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->directory));
        }
        ((FldResource *)resource)->scaleXBits = 0x3F800000;
        ((FldResource *)resource)->scaleYBits = 0x3F800000;
        ((FldResource *)resource)->scaleZBits = 0x3F800000;
        return 1;
    }
    return 0;
}

/* Find the first non-effect property frame with the requested ID; also publish its flag. */
/* measured: typed clump-pointer reads change this body; retain only the marked cursor reads. */
// FUN_00151580
s32 FldResource_FindFrameForId(u8 *resource, s32 entryId, s32 *flagsOut)
{
    FldResource *clumpResource;
    KClumpIntPropertyResult kindProperty;
    KClumpIntPropertyResult idProperty;
    KClumpIntPropertyResult flagsProperty;
    s32 clumpIndex;
    s32 propertyIndex;
    u8 *clumpCursor;
    s32 result;
    s32 propertyCount;

    result = 0;
    for (clumpIndex = 0; clumpIndex < ((FldResource *)resource)->clumpCount; clumpIndex++) {
        clumpCursor = resource + clumpIndex * 4;
        clumpResource = (FldResource *)clumpCursor;
        propertyCount = K_Clump_CountIntUsrData((void *)(clumpResource->clumps[0]), (const char *)D_005EFD20);
        for (propertyIndex = 0; propertyIndex < propertyCount; propertyIndex++) {
            K_Clump_GetIntUsrDataAt(&idProperty, (void *)(clumpResource->clumps[0]), (const char *)D_005EFD40, propertyIndex);
            if (idProperty.value == 0) {
                kAssertFail((const char *)D_005EFC80, 0x622);
            }
            K_Clump_GetIntUsrDataAt(&kindProperty, (void *)(clumpResource->clumps[0]), (const char *)D_005EFD20, propertyIndex);
            K_Clump_GetIntUsrDataAt(&flagsProperty, (void *)((FldResource *)clumpCursor)->clumps[0], (const char *)D_005EFD60, propertyIndex);
            if (flagsProperty.value != 0) {
                *flagsOut = 1;
            } else {
                *flagsOut = 0;
            }
            if (kindProperty.value != 1 && entryId == idProperty.value) {
                result = (s32)kindProperty.frame;
                goto out;
            }
        }
    }
out:
    return result;
}

/* Read clump user properties and request the model/effect assets for each entry. */
// FUN_00151710
void FldResource_RequestEntryLoads(u8 *resource)
{
    FldResource *fieldResource = (FldResource *)resource;
    FldResource *clumpResource;
    s32 propertyCount;
    u8 *clumpCursor;
    u32 clumpIndex;
    s32 propertyIndex;
    u32 modelSize;
    s32 effectSize;
    KClumpIntPropertyResult kindProperty;
    KClumpIntPropertyResult assetProperty;
    KClumpIntPropertyResult flagsProperty;
    KClumpIntPropertyResult idProperty;
    KClumpIntPropertyResult hiddenProperty;
    char modelPath[0x40];
    char modelSuffix[0x40];
    char effectPath[0x40];
    char effectSuffix[0x40];
    char sharedModelPath[0x40];
    char sharedModelSuffix[0x40];
    s32 modelData;

    for (clumpIndex = 0; clumpIndex < ((FldResource *)resource)->clumpCount; clumpIndex++) {
        clumpCursor = resource + clumpIndex * 4;
        clumpResource = (FldResource *)clumpCursor;
        propertyCount = K_Clump_CountIntUsrData((void *)(clumpResource->clumps[0]), (const char *)D_005EFD20);
        for (propertyIndex = 0; propertyIndex < propertyCount; propertyIndex++) {
            K_Clump_GetIntUsrDataAt(&assetProperty, (void *)(clumpResource->clumps[0]), (const char *)D_005EFD80, propertyIndex);
            if (assetProperty.value != 0) {
                K_Clump_GetIntUsrDataAt(&idProperty, (void *)(clumpResource->clumps[0]), (const char *)D_005EFD40, propertyIndex);
                if (idProperty.value == 0) {
                    kAssertFail((const char *)D_005EFC80, 0x65A);
                }
                ((FldResource *)(resource + fieldResource->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].id = (u16)idProperty.value;
                K_Clump_GetIntUsrDataAt(&hiddenProperty, (void *)(clumpResource->clumps[0]), (const char *)D_005EFD60, propertyIndex);
                if (hiddenProperty.value != 0) {
                    ((FldResource *)(resource + ((FldResource *)resource)->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].flags = 2;
                }
                K_Clump_GetIntUsrDataAt(&kindProperty, (void *)(clumpResource->clumps[0]), (const char *)D_005EFD20, propertyIndex);
                ((FldResource *)(resource + fieldResource->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].type = (u16)kindProperty.value;
                if (kindProperty.value == 0) {
                    if (iGpffffb204 == 0) {
                        strcpy(modelPath, D_005EFD98);
                        sprintf(modelSuffix, &iGpffff9e10, ((FldResource *)resource)->majorId);
                        strcat(modelPath, modelSuffix);
                        sprintf(modelSuffix, D_005EFDA8, assetProperty.value);
                        strcat(modelPath, modelSuffix);
                        ((FldResource *)(resource + ((FldResource *)resource)->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].model = (s32)mdlCreateModelObjectFromData(4, (u16)assetProperty.value, modelPath, 0);
                    } else {
                        strcpy(modelPath, D_005EFDB8);
                        sprintf(modelSuffix, &iGpffff9e10, ((FldResource *)resource)->majorId);
                        strcat(modelPath, modelSuffix);
                        sprintf(modelSuffix, D_005EFDA8, assetProperty.value);
                        strcat(modelPath, modelSuffix);
                        modelData = H_Cdvd_LookupRequest((s32)modelPath, (s32 *)&modelSize);
                        ((FldResource *)(resource + ((FldResource *)resource)->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].model = (s32)mdlCreateModelObjectFromMemory(4, (u16)assetProperty.value, (void *)modelData, modelSize, 0);
                    }
                } else if (kindProperty.value == 1) {
                    if (iGpffffb204 == 0) {
                        strcpy(effectPath, D_005EFDC8);
                        sprintf(effectSuffix, &iGpffff9e10, ((FldResource *)resource)->majorId);
                        strcat(effectPath, effectSuffix);
                        sprintf(effectSuffix, D_005EFDD8, assetProperty.value);
                        strcat(effectPath, effectSuffix);
                        func_00440b68((const char *)&iGpffff9df0, (const char *)D_005EFC80, 0x6A1);
                        ((FldResource *)(resource + fieldResource->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].file = (s32)H_Cdvd_AcquireDirectory((u8 *)(effectPath), 0);
                        if (((FldResource *)(resource + ((FldResource *)resource)->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].file == 0) {
                            kAssertFail((const char *)D_005EFC80, 0x6A2);
                        }
                    } else {
                        strcpy(effectPath, D_005EFDE8);
                        sprintf(effectSuffix, &iGpffff9e10, ((FldResource *)resource)->majorId);
                        strcat(effectPath, effectSuffix);
                        sprintf(effectSuffix, D_005EFDD8, assetProperty.value);
                        strcat(effectPath, effectSuffix);
                        ((FldResource *)(resource + ((FldResource *)resource)->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].file = H_Cdvd_LookupRequest((s32)effectPath, &effectSize);
                    }
                } else if (kindProperty.value == 2) {
                    strcpy(sharedModelPath, D_005EFE00);
                    sprintf(sharedModelSuffix, D_005EFDA8, assetProperty.value);
                    strcat(sharedModelPath, sharedModelSuffix);
                    ((FldResource *)(resource + ((FldResource *)resource)->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].model = (s32)mdlCreateModelObjectFromData(4, (u16)(assetProperty.value + 0x3E8), sharedModelPath, 0);
                }
                K_Clump_GetIntUsrDataAt(&flagsProperty, (void *)((FldResource *)clumpCursor)->clumps[0], (const char *)D_005EFE10, propertyIndex);
                if (kindProperty.value == 0) {
                    ((FldResource *)(resource + ((FldResource *)resource)->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].flags |= (u16)flagsProperty.value;
                }
                ((FldResource *)(resource + ((FldResource *)resource)->entryCount * (s32)sizeof(FldResourceEntry)))->entries[0].frame = (s32)kindProperty.frame;
                ((FldResource *)resource)->entryCount = ((FldResource *)resource)->entryCount + 1;
            }
        }
    }
}

/* Wait for every entry, apply model placements, create effects and release temporary load state. */
// FUN_00151C80
s32 FldResource_TryInstallEntries(u8 *resource)
{
    FldResource *fieldResource = (FldResource *)resource;
    u32 checkIndex;
    u32 installIndex;

    for (checkIndex = 0; checkIndex < fieldResource->entryCount; checkIndex++) {
        if (((FldResource *)resource)->entries[checkIndex].type == 0 || ((FldResource *)resource)->entries[checkIndex].type == 2) {
            if ((u32)((FldResource *)resource)->entries[checkIndex].model == 0) {
                kAssertFail((const char *)D_005EFC80, 0x6E4);
            }
            if (mdlPrepareModel((u8 *)(u32)((FldResource *)resource)->entries[checkIndex].model) == 0) {
                return 0;
            }
        } else if (((FldResource *)resource)->entries[checkIndex].type == 1) {
            if (iGpffffb204 == 0 && (u8 *)((FldResource *)resource)->entries[checkIndex].file != NULL && (s32)H_Cdvd_IsFileLoaded((struct HCdvd *)((s32)(u8 *)((FldResource *)resource)->entries[checkIndex].file)) == 0) {
                return 0;
            }
        }
    }
    for (installIndex = 0; installIndex < ((FldResource *)resource)->entryCount; installIndex++) {
        if (((FldResource *)resource)->entries[installIndex].type == 0 || ((FldResource *)resource)->entries[installIndex].type == 2) {
            mdlApplyModelMatrix((void *)((FldResource *)resource)->entries[installIndex].model, func_003e9700((RwFrame *)((FldResource *)resource)->entries[installIndex].frame), 0);
            if (((FldResource *)resource)->entries[installIndex].flags & 1) {
                mdlSetLayerWeight((void *)((FldResource *)resource)->entries[installIndex].model, 0, 0.0f);
            } else {
                mdlDispatchAnimIfPresent((void *)((FldResource *)resource)->entries[installIndex].model, 0, 0, 8, 1);
            }
        } else if (((FldResource *)resource)->entries[installIndex].type == 1) {
            if (iGpffffb204 == 0) {
                if (((FldResource *)resource)->entries[installIndex].filePtr != NULL) {
                    MEMBER(s32, resource + installIndex * (s32)sizeof(FldResourceEntry), FldResource, entries[0].effect) = mdlEffectCreateFromResource((u32)((HCdvdRequest *)(((FldResource *)resource)->entries[installIndex].filePtr))->data);
                    mdlEffectSetChildPositionVec(MEMBER(void *, resource + installIndex * (s32)sizeof(FldResourceEntry), FldResource, entries[0].effect), (f32 *)((u8 *)func_003e9700((RwFrame *)((FldResource *)resource)->entries[installIndex].frame) + 0x30));
                    H_Cdvd_Destroy((struct HCdvd *)(((FldResource *)resource)->entries[installIndex].filePtr));
                    ((FldResource *)resource)->entries[installIndex].filePtr = NULL;
                }
            } else if (((FldResource *)resource)->entries[installIndex].filePtr != NULL) {
                MEMBER(s32, resource + installIndex * (s32)sizeof(FldResourceEntry), FldResource, entries[0].effect) = mdlEffectCreateFromResource((s32)(u8 *)((FldResource *)resource)->entries[installIndex].file);
                mdlEffectSetChildPositionVec(MEMBER(void *, resource + installIndex * (s32)sizeof(FldResourceEntry), FldResource, entries[0].effect), (f32 *)((u8 *)func_003e9700((RwFrame *)((FldResource *)resource)->entries[installIndex].frame) + 0x30));
                ((FldResource *)resource)->entries[installIndex].filePtr = NULL;
            }
        }
    }
    if (fieldResource->loadWork != NULL) {
        if (((FldResource *)resource)->majorId >= 0x28 && ((FldResource *)resource)->majorId < 0x31) {
            if ((u32)((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->textureNames != 0) {
                ((FldResourceWork *)iGpffff9db0)->textureNames = (u32)((FldResourceLoadWork *)((FldResource *)resource)->loadWork)->textureNames;
            }
        } else {
            K_Clump_FreeTextureNameList((u32 *)(u8 *)((FldResourceLoadWork *)fieldResource->loadWork)->textureNames);
        }
        jtbl_008873EC[0](fieldResource->loadWork);
        ((FldResource *)resource)->loadWork = NULL;
    }
    return 1;
}

/* Destroy the owned worlds or clumps, entry models/effects and resource allocation. */
/* Typed object/entry cursors preserve the pointer and word aliases of the owned allocations. */
// FUN_00151F80
void FldResource_Destroy(u8 *resource)
{
    s32 primaryWorld;
    u32 entryIndex;
    u32 clumpIndex;
    u8 *clumpCursor;
    u8 *entryCursor;

    if (((FldResource *)resource)->flags & 1) {
        primaryWorld = ((FldResource *)resource)->primaryObject;
        if (primaryWorld != 0 && primaryWorld != ((FldResource *)resource)->primaryDrawObject) {
            func_003c9d40((void *)primaryWorld);
        }
        if (((FldResource *)resource)->primaryDrawObject != 0) {
            func_003c9d40((void *)((FldResource *)resource)->primaryDrawObject);
        }
        if (((FldResource *)resource)->alternateObject != 0) {
            func_003c9d40((void *)((FldResource *)resource)->alternateObject);
        }
        if (((FldResource *)resource)->secondaryObject != 0) {
            func_003c9d40((void *)((FldResource *)resource)->secondaryObject);
        }
    } else {
        hMaestroFreeListSet((u8 *)((FldResource *)resource)->primaryDrawObject);
        if (((FldResource *)resource)->primaryObject != 0) {
            func_003c0700((void *)((FldResource *)resource)->primaryObject);
        }
        if (((FldResource *)resource)->alternateObject != 0) {
            func_003c0700((void *)((FldResource *)resource)->alternateObject);
        }
        if (((FldResource *)resource)->secondaryObject != 0) {
            func_003c0700((void *)((FldResource *)resource)->secondaryObject);
        }
    }
    for (clumpIndex = 0; clumpIndex < ((FldResource *)resource)->clumpCount; clumpIndex++) {
        clumpCursor = resource + clumpIndex * 4;
        hMaestroFreeListSet((u8 *)((FldResource *)clumpCursor)->drawObjects[0]);
        func_003c0700((void *)((FldResource *)clumpCursor)->clumps[0]);
    }
    for (entryIndex = 0; entryIndex < ((FldResource *)resource)->entryCount; entryIndex++) {
        entryCursor = resource + entryIndex * (s32)sizeof(FldResourceEntry);
        if (((FldResource *)entryCursor)->entries[0].type == 0 || ((FldResource *)entryCursor)->entries[0].type == 2) {
            mdlDestroyModelObject((u8 *)(((FldResource *)entryCursor)->entries[0].model));
        } else if (((FldResource *)entryCursor)->entries[0].type == 1) {
            mdlEffectDestroy((u8 *)(((FldResource *)entryCursor)->entries[0].effect));
        }
    }
    if (((FldResource *)resource)->animation != 0) {
        func_003bbb60((void *)((FldResource *)resource)->animation);
    }
    if (((FldResource *)resource)->hbnData != 0) {
        jtbl_008873EC[0]((void *)((FldResource *)resource)->hbnData);
    }
    jtbl_008873EC[0](resource);
}

/* Saves light colors and transform, moves the camera and lights to the selected world, and sets
 * draw state. The context arrives in the callback's second argument. */
// FUN_00152170
void FldResource_BeginDrawState(u8 *command, u8 *resource)
{
    FldResource *fieldResource = (FldResource *)resource;
    typedef struct { u32 w0; u32 w1; } CopyPair;
    u8 *gs;
    void *raster;
    u8 *cam;
    CopyPair *src;
    CopyPair *dst;
    u32 w0;
    u32 w1;
    s32 n;
    s32 flags;
    s32 light;

    raster = (void *)(u32)kwlnGetCamera();
    gs = (u8 *)D_00887300;
    (*(RwBool (**)(RwRenderState, void *))gs)(0x14, (void *)2);
    func_003e8110((u32)raster);
    cam = (u8 *)(u32)K_Clump_GetLightA();
    ((FldResource *)resource)->savedAmbientColor = ((struct RpLight *)cam)->color;
    cam = (u8 *)(u32)K_Clump_GetLightB();
    ((FldResource *)resource)->savedDirectionalColor = ((struct RpLight *)cam)->color;
    src = (CopyPair *)((u8 *)((struct RpLight *)(u8 *)(u32)K_Clump_GetLightB())->object.parent + 0x10);
    dst = (CopyPair *)fieldResource->savedLightMatrix;
    n = 8;
    do {
        w0 = src->w0;
        w1 = src->w1;
        src++;
        n--;
        dst->w0 = w0;
        dst->w1 = w1;
        dst++;
    } while (n > 0);
    if (resrcMngGetColorValue() != 0) {
        func_003c38b0((RpLight *)(u32)K_Clump_GetLightA(), (const RwRGBAReal *)resrcMngGetColorValue());
        func_003c38b0((RpLight *)(u32)K_Clump_GetLightB(), (const RwRGBAReal *)resrcMngGetColorTarget());
        func_003e9cb0((RwFrame *)((struct RpLight *)(u8 *)(u32)K_Clump_GetLightB())->object.parent,
                      (const RwMatrix *)resrcMngGetTransform(), rwCOMBINEREPLACE);
    }
    ((struct RpLight *)(u8 *)(u32)K_Clump_GetLightB())->object.flags = 3;
    K_Clump_GetLightB();
    if ((s32)((FldResource *)resource)->flags & 1) {
        func_003cbc60(K_Clump_GetWorld(), (u8 *)raster);
        flags = (s32)((FldResource *)resource)->flags;
        if (flags & 0x80000000) {
            func_003cbc10((RpWorld *)((FldResource *)resource)->primaryDrawObject, (RwCamera *)raster);
        } else if (flags & 0x40000000) {
            light = ((FldResource *)resource)->alternateObject;
            if (light != 0) {
                func_003cbc10((RpWorld *)(u32)light, (RwCamera *)raster);
            }
        } else if (flags & 0x20000000) {
            light = ((FldResource *)resource)->secondaryObject;
            if (light != 0) {
                func_003cbc10((RpWorld *)(u32)light, (RwCamera *)raster);
            }
        } else {
            func_003cbc10((RpWorld *)((FldResource *)resource)->primaryObject, (RwCamera *)raster);
        }
        func_003cbf30((RpWorld *)(u32)K_Clump_GetWorld(), (RpLight *)(u32)K_Clump_GetLightA());
        func_003cbf30((RpWorld *)(u32)K_Clump_GetWorld(), (RpLight *)(u32)K_Clump_GetLightB());
        flags = (s32)((FldResource *)resource)->flags;
        if (flags & 0x80000000) {
            func_003cbe80((RpWorld *)(fieldResource->primaryDrawObject), (RpLight *)(u32)K_Clump_GetLightA());
            func_003cbe80((RpWorld *)((FldResource *)resource)->primaryDrawObject, (RpLight *)(u32)K_Clump_GetLightB());
        } else if (flags & 0x40000000) {
            func_003cbe80((RpWorld *)(fieldResource->alternateObject), (RpLight *)(u32)K_Clump_GetLightA());
            func_003cbe80((RpWorld *)((FldResource *)resource)->alternateObject, (RpLight *)(u32)K_Clump_GetLightB());
        } else if ((flags & 0x20000000) && (((FldResource *)resource)->secondaryObject != 0)) {
            func_003cbe80((RpWorld *)(fieldResource->secondaryObject), (RpLight *)(u32)K_Clump_GetLightA());
            func_003cbe80((RpWorld *)(fieldResource->secondaryObject), (RpLight *)(u32)K_Clump_GetLightB());
        } else {
            func_003cbe80((RpWorld *)(fieldResource->primaryObject), (RpLight *)(u32)K_Clump_GetLightA());
            func_003cbe80((RpWorld *)((FldResource *)resource)->primaryObject, (RpLight *)(u32)K_Clump_GetLightB());
        }
    } else {
        func_003cbf30((RpWorld *)(u32)K_Clump_GetWorld(), (RpLight *)(u32)K_Clump_GetLightC());
    }
    func_003e8120((u32)raster);
    gs = (u8 *)D_00887300;
    (*(RwBool (**)(RwRenderState, void *))gs)(6, (void *)1);
    (*(RwBool (**)(RwRenderState, void *))gs)(8, (void *)1);
    RpSkyRenderStateSet(2, (void *)0x44);
    RpSkyRenderStateSet(3, (void *)0x717FB);
    (*(RwBool (**)(RwRenderState, void *))gs)(0x14, (void *)2);
    if (iGpffffba48 == 1) {
        (*(RwBool (**)(RwRenderState, void *))gs)(0xE, (void *)1);
        (*(RwBool (**)(RwRenderState, void *))gs)(0xF,
            (void *)(iGpffffba54 | (((u32)iGpffffba50 << 8) | (((u32)iGpffffba58 << 0x18) | ((u32)iGpffffba4c << 0x10)))));
        (*(RwBool (**)(RwRenderState, void *))gs)(0x10, (void *)1);
    }
}

/* Restore the global world camera/lights and the light state saved by BeginDrawState. */
// FUN_00152630
void FldResource_EndDrawState(u8 *command, u8 *resource)
{
    FldResource *fieldResource = (FldResource *)resource;
    u8 *camera;
    u8 *ambientWorld;
    u8 *directionalWorld;
    u8 *thirdLightWorld;

    camera = (void *)(u32)kwlnGetCamera();
    func_003e8110((u32)camera);
    if (((FldResource *)resource)->flags & 1) {
        if (((FldResource *)resource)->flags & 0x80000000) {
            func_003cbf30((RpWorld *)(u32)fieldResource->primaryDrawObject, (RpLight *)(u32)K_Clump_GetLightA());
            func_003cbf30((RpWorld *)(u32)((FldResource *)resource)->primaryDrawObject, (RpLight *)(u32)K_Clump_GetLightB());
        } else if (((FldResource *)resource)->flags & 0x40000000) {
            func_003cbf30((RpWorld *)(u32)fieldResource->alternateObject, (RpLight *)(u32)K_Clump_GetLightA());
            func_003cbf30((RpWorld *)(u32)((FldResource *)resource)->alternateObject, (RpLight *)(u32)K_Clump_GetLightB());
        } else if ((((FldResource *)resource)->flags & 0x20000000) && fieldResource->secondaryObject != 0) {
            func_003cbf30((RpWorld *)(u32)fieldResource->secondaryObject, (RpLight *)(u32)K_Clump_GetLightA());
            func_003cbf30((RpWorld *)(u32)((FldResource *)resource)->secondaryObject, (RpLight *)(u32)K_Clump_GetLightB());
        } else {
            func_003cbf30((RpWorld *)(u32)fieldResource->primaryObject, (RpLight *)(u32)K_Clump_GetLightA());
            func_003cbf30((RpWorld *)(u32)((FldResource *)resource)->primaryObject, (RpLight *)(u32)K_Clump_GetLightB());
        }
        ambientWorld = (void *)(u32)K_Clump_GetWorld();
        func_003cbe80((RpWorld *)ambientWorld, (RpLight *)(u32)K_Clump_GetLightA());
        directionalWorld = (void *)(u32)K_Clump_GetWorld();
        func_003cbe80((RpWorld *)directionalWorld, (RpLight *)(u32)K_Clump_GetLightB());
        if (((FldResource *)resource)->flags & 0x80000000) {
            func_003cbc60(((FldResource *)resource)->primaryDrawObject, (u8 *)camera);
        } else if (((FldResource *)resource)->flags & 0x40000000) {
            func_003cbc60(((FldResource *)resource)->alternateObject, (u8 *)camera);
        } else if ((((FldResource *)resource)->flags & 0x20000000) && ((FldResource *)resource)->secondaryObject != 0) {
            func_003cbc60(((FldResource *)resource)->secondaryObject, (u8 *)camera);
        } else {
            func_003cbc60(((FldResource *)resource)->primaryObject, (u8 *)camera);
        }
        func_003cbc10((RpWorld *)(u32)K_Clump_GetWorld(), (RwCamera *)camera);
    } else {
        thirdLightWorld = (void *)(u32)K_Clump_GetWorld();
        func_003cbe80((RpWorld *)thirdLightWorld, (RpLight *)(u32)K_Clump_GetLightC());
    }
    func_003c38b0((RpLight *)(u32)K_Clump_GetLightA(), &fieldResource->savedAmbientColor);
    func_003c38b0((RpLight *)(u32)K_Clump_GetLightB(), &fieldResource->savedDirectionalColor);
    func_003e9cb0((RwFrame *)(u32)(s32)(((struct RpLight *)(u8 *)(u32)K_Clump_GetLightB())->object.parent),
                  (const RwMatrix *)fieldResource->savedLightMatrix, rwCOMBINEREPLACE);
    ((struct RpLight *)(u8 *)(u32)K_Clump_GetLightB())->object.flags = 3;
    K_Clump_GetLightB();
    func_003e8120((u32)camera);
}

/* Queue selected world/clumps and bracket their drawing with light-state callbacks. */
// FUN_00152930
void FldResource_QueueDrawCallbacks(u8 *list, u8 *resource)
{
    FldResource *fieldResource = (FldResource *)resource;
    u8 *worldCommand;
    u8 *primaryCommand;
    u8 *clumpCommand;
    s32 primaryObject;
    u32 flags;
    u32 i;

    primaryCommand = NULL;
    flags = ((FldResource *)resource)->flags;
    if (flags & 1) {
        primaryObject = ((FldResource *)resource)->primaryObject;
        if (primaryObject != 0) {
            if (flags & 0x80000000) {
                worldCommand = sdkOtQueueWorld(list, ((FldResource *)resource)->primaryDrawObject);
            } else if (flags & 0x40000000) {
                worldCommand = sdkOtQueueWorld(list, ((FldResource *)resource)->alternateObject);
            } else if ((flags & 0x20000000) && ((FldResource *)resource)->secondaryObject != 0) {
                worldCommand = sdkOtQueueWorld(list, ((FldResource *)resource)->secondaryObject);
            } else {
                worldCommand = sdkOtQueueWorld(list, primaryObject);
            }
            ((PrimQueueDrawNode *)worldCommand)->begin.callback = (void (*)(void))FldResource_BeginDrawState;
            ((PrimQueueDrawNode *)worldCommand)->begin.argument.data = resource;
            ((PrimQueueDrawNode *)worldCommand)->begin.endCallback = (void (*)(void))FldResource_EndDrawState;
            ((PrimQueueDrawNode *)worldCommand)->endArgument.data = resource;
        }
    } else {
        if (flags & 0x80000000) {
            if (((FldResource *)resource)->primaryDrawObject != 0) {
                primaryCommand = sdkOtQueueClump(list, ((FldResource *)resource)->primaryDrawObject);
            } else {
                primaryCommand = PrimQueueSkyStateEnter(list, ((FldResource *)resource)->primaryObject);
            }
        } else if (flags & 0x40000000) {
            primaryCommand = PrimQueueSkyStateEnter(list, ((FldResource *)resource)->alternateObject);
        } else if (flags & 0x20000000) {
            if (((FldResource *)resource)->secondaryObject != 0) {
                primaryCommand = PrimQueueSkyStateEnter(list, ((FldResource *)resource)->secondaryObject);
            }
        }
        if (primaryCommand != NULL) {
            ((PrimQueueDrawNode *)primaryCommand)->begin.callback = (void (*)(void))FldResource_BeginDrawState;
            ((PrimQueueDrawNode *)primaryCommand)->begin.argument.data = resource;
            ((PrimQueueDrawNode *)primaryCommand)->begin.endCallback = (void (*)(void))FldResource_EndDrawState;
            ((PrimQueueDrawNode *)primaryCommand)->endArgument.data = resource;
        }
    }
    if (!(((FldResource *)resource)->flags & 0xC0000000)) {
        for (i = 0; i < fieldResource->clumpCount; i++) {
            if (((FldResource *)resource)->drawObjects[i] != 0) {
                clumpCommand = sdkOtQueueClump(list, ((FldResource *)resource)->drawObjects[i]);
            } else {
                clumpCommand = PrimQueueSkyStateEnter(list, ((FldResource *)resource)->clumps[i]);
            }
            if (clumpCommand != NULL && i == 0) {
                ((PrimQueueDrawNode *)clumpCommand)->begin.callback = (void (*)(void))FldResource_BeginDrawState;
                ((PrimQueueDrawNode *)clumpCommand)->begin.argument.data = resource;
            }
            if (clumpCommand != NULL && i == ((FldResource *)resource)->clumpCount - 1) {
                ((PrimQueueDrawNode *)clumpCommand)->begin.endCallback = (void (*)(void))FldResource_EndDrawState;
                ((PrimQueueDrawNode *)clumpCommand)->endArgument.data = resource;
            }
        }
    }
}

/* Queue the primary clump pass and attach draw-state callbacks to its first command. */
/* PrimQueueDrawNode names both callback ABI slots and their contexts. */
// FUN_00152BB0
void FldResource_QueueDrawCallbacksPrimary(u8 *list, u8 *resource)
{
    u8 *primaryCommand;
    u8 *clumpCommand;
    u32 i;

    primaryCommand = NULL;
    if (!(((FldResource *)resource)->flags & 1)) {
        if ((((FldResource *)resource)->flags & 0x80000000) && (u8 *)((FldResource *)resource)->primaryDrawObject != NULL) {
            primaryCommand = sdkOtQueueClumpPrimaryPass(list, ((FldResource *)resource)->primaryDrawObject);
        }
        if (primaryCommand != NULL) {
            ((PrimQueueDrawNode *)primaryCommand)->begin.callback = (void (*)(void))FldResource_BeginDrawState;
            ((PrimQueueDrawNode *)primaryCommand)->begin.argument.data = resource;
            ((PrimQueueDrawNode *)primaryCommand)->begin.endCallback = (void (*)(void))FldResource_EndDrawState;
            ((PrimQueueDrawNode *)primaryCommand)->endArgument.data = resource;
        }
    }
    if (!(((FldResource *)resource)->flags & 0xC0000000)) {
        for (i = 0; i < ((FldResource *)resource)->clumpCount; i++) {
            if ((u8 *)(((FldResource *)resource)->drawObjects[i]) != NULL) {
                clumpCommand = sdkOtQueueClumpPrimaryPass(list, ((FldResource *)resource)->drawObjects[i]);
                if (clumpCommand != NULL && i == 0) {
                    ((PrimQueueDrawNode *)clumpCommand)->begin.callback = (void (*)(void))FldResource_BeginDrawState;
                    ((PrimQueueDrawNode *)clumpCommand)->begin.argument.data = resource;
                    ((PrimQueueDrawNode *)clumpCommand)->begin.endCallback = (void (*)(void))FldResource_EndDrawState;
                    ((PrimQueueDrawNode *)clumpCommand)->endArgument.data = resource;
                }
            }
        }
    }
}

/* Queue the secondary clump pass with the selected alternate objects and callbacks. */
/* PrimQueueDrawNode names both callback ABI slots and their contexts. */
// FUN_00152CD0
void FldResource_QueueDrawCallbacksSecondary(u8 *list, u8 *resource)
{
    u8 *primaryCommand;
    u8 *clumpCommand;
    u32 i;

    primaryCommand = NULL;
    if (!(((FldResource *)resource)->flags & 1)) {
        if ((((FldResource *)resource)->flags & 0x80000000)) {
            if (((FldResource *)resource)->primaryDrawObject != 0) {
                primaryCommand = sdkOtQueueClumpSecondaryPass(list, ((FldResource *)resource)->primaryDrawObject);
            }
        } else if ((((FldResource *)resource)->flags & 0x40000000)) {
            if (((FldResource *)resource)->alternateObject != 0) {
                primaryCommand = PrimQueueSkyStateEnter(list, ((FldResource *)resource)->alternateObject);
            }
        } else if ((((FldResource *)resource)->flags & 0x20000000)) {
            if (((FldResource *)resource)->secondaryObject != 0) {
                primaryCommand = PrimQueueSkyStateEnter(list, ((FldResource *)resource)->secondaryObject);
            }
        }
        if (primaryCommand != NULL) {
            ((PrimQueueDrawNode *)primaryCommand)->begin.callback = (void (*)(void))FldResource_BeginDrawState;
            ((PrimQueueDrawNode *)primaryCommand)->begin.argument.data = resource;
            ((PrimQueueDrawNode *)primaryCommand)->begin.endCallback = (void (*)(void))FldResource_EndDrawState;
            ((PrimQueueDrawNode *)primaryCommand)->endArgument.data = resource;
        }
    }
    if (!(((FldResource *)resource)->flags & 0xC0000000)) {
        for (i = 0; i < ((FldResource *)resource)->clumpCount; i++) {
            if ((u8 *)(((FldResource *)resource)->drawObjects[i]) != NULL) {
                clumpCommand = sdkOtQueueClumpSecondaryPass(list, ((FldResource *)resource)->drawObjects[i]);
                if (clumpCommand != NULL && i == 0) {
                    ((PrimQueueDrawNode *)clumpCommand)->begin.callback = (void (*)(void))FldResource_BeginDrawState;
                    ((PrimQueueDrawNode *)clumpCommand)->begin.argument.data = resource;
                    ((PrimQueueDrawNode *)clumpCommand)->begin.endCallback = (void (*)(void))FldResource_EndDrawState;
                    ((PrimQueueDrawNode *)clumpCommand)->endArgument.data = resource;
                }
            }
        }
    }
}

/* Twelve-byte vectors and tolerances sit in quadword-aligned stack slots; resource pointers, loop
 * bounds and the post-rotate frame are reloaded. */
#pragma push
/* Translate clump frames and models; rotate effect positions about the supplied angle first. Typed
 * matrix bit members keep the matrix initialization as integer stores. */
// FUN_00152E50
/* measured: retail's block lifetimes need copy propagation disabled for this function. */
#pragma opt_propagation off
void FldResource_TransformFrames(u8 *resource, u8 *translation, f32 angle)
{
    struct {
        Vec3 RWALIGN(trans, 16);
        union {
            Vec3 vector;
            struct { s64 xy; f32 z; } bits;
        } RWALIGN(axis, 16);
        RwMatrixTolerance RWALIGN(t3, 16);
        Vec3 RWALIGN(v3, 16);
        RwMatrixTolerance RWALIGN(t2, 16);
        Vec3 RWALIGN(v2, 16);
        RwMatrixTolerance RWALIGN(t1, 16);
        Vec3 RWALIGN(v1, 16);
        RwMatrixTolerance RWALIGN(t0, 16);
        Vec3 RWALIGN(v0, 16);
    } stk;
    u16 kind;
    u32 i;
    u8 *mtx2;
    u32 j;
    u8 *frame;
    u8 *frame2;
    u8 *frame3;
    u8 *frame4;
    u8 *mtx;
    u8 *res;
    u8 *res2;
    u8 *res3;
    u8 *res4;

    if (!((s32)((FldResource *)resource)->flags & 1)) {
        res = (u8 *)((FldResource *)resource)->primaryObject;
        if (res != NULL) {
            frame = (u8 *)((RwObject *)res)->parent;
            mtx = (u8 *)func_003e9700((RwFrame *)frame);
            stk.v0 = ((RwMatrix *)mtx)->pos;
            stk.v0.x += ((Vec3 *)translation)->x;
            stk.v0.y += ((Vec3 *)translation)->y;
            stk.v0.z += ((Vec3 *)translation)->z;
            ((RwFrame *)frame)->modelling.pos = stk.v0;
            RwEngineGetMatrixTolerances(&stk.t0);
            RwMatrixOptimize((RwMatrix *)&((RwFrame *)frame)->modelling, &stk.t0);
            func_003e9680((RwFrame *)frame);
        }
        res2 = (u8 *)((FldResource *)resource)->alternateObject;
        if (res2 != NULL) {
            frame2 = (u8 *)((RwObject *)res2)->parent;
            mtx = (u8 *)func_003e9700((RwFrame *)frame2);
            stk.v1 = ((RwMatrix *)mtx)->pos;
            stk.v1.x += ((Vec3 *)translation)->x;
            stk.v1.y += ((Vec3 *)translation)->y;
            stk.v1.z += ((Vec3 *)translation)->z;
            ((RwFrame *)frame2)->modelling.pos = stk.v1;
            RwEngineGetMatrixTolerances(&stk.t1);
            RwMatrixOptimize((RwMatrix *)&((RwFrame *)frame2)->modelling, &stk.t1);
            func_003e9680((RwFrame *)frame2);
        }
        res3 = (u8 *)((FldResource *)resource)->secondaryObject;
        if (res3 != NULL) {
            frame3 = (u8 *)((RwObject *)res3)->parent;
            mtx = (u8 *)func_003e9700((RwFrame *)frame3);
            stk.v2 = ((RwMatrix *)mtx)->pos;
            stk.v2.x += ((Vec3 *)translation)->x;
            stk.v2.y += ((Vec3 *)translation)->y;
            stk.v2.z += ((Vec3 *)translation)->z;
            ((RwFrame *)frame3)->modelling.pos = stk.v2;
            RwEngineGetMatrixTolerances(&stk.t2);
            RwMatrixOptimize((RwMatrix *)&((RwFrame *)frame3)->modelling, &stk.t2);
            func_003e9680((RwFrame *)frame3);
        }
    }
    i = 0;
    while (i < ((FldResource *)resource)->clumpCount) {
        res4 = (u8 *)((FldResource *)resource)->clumps[i];
        if (res4 != NULL) {
            frame4 = (u8 *)((RwObject *)res4)->parent;
            mtx = (u8 *)func_003e9700((RwFrame *)frame4);
            stk.v3 = ((RwMatrix *)mtx)->pos;
            stk.v3.x += ((Vec3 *)translation)->x;
            stk.v3.y += ((Vec3 *)translation)->y;
            stk.v3.z += ((Vec3 *)translation)->z;
            ((RwFrame *)frame4)->modelling.pos = stk.v3;
            RwEngineGetMatrixTolerances(&stk.t3);
            RwMatrixOptimize((RwMatrix *)&((RwFrame *)frame4)->modelling, &stk.t3);
            func_003e9680((RwFrame *)frame4);
        }
        i += 1;
    }
    j = 0;
    while (j < ((FldResource *)resource)->entryCount) {
        kind = ((FldResource *)resource)->entries[j].type;
        if (kind == 0 || kind == 2) {
            mdlTranslateMatrix((struct RwMatrix *)(((FldResource *)resource)->entries[j].model), (const struct RwV3d *)(translation), 2);
        } else if (kind == 1) {
            {
                s64 axisXY = D_005EFE28[0];
                f32 axisZ = D_005EFE30[0];
                stk.axis.bits.xy = axisXY;
                stk.axis.bits.z = axisZ;
            }
            mtx2 = (u8 *)func_003e0f80();
            ((RwMatrix *)mtx2)->atZBits = 0x3F800000;
            ((RwMatrix *)mtx2)->upYBits = 0x3F800000;
            ((RwMatrix *)mtx2)->rightXBits = 0x3F800000;
            ((RwMatrix *)mtx2)->upXBits = 0;
            ((RwMatrix *)mtx2)->rightZBits = 0;
            ((RwMatrix *)mtx2)->rightYBits = 0;
            ((RwMatrix *)mtx2)->atYBits = 0;
            ((RwMatrix *)mtx2)->atXBits = 0;
            ((RwMatrix *)mtx2)->upZBits = 0;
            ((RwMatrix *)mtx2)->posZBits = 0;
            ((RwMatrix *)mtx2)->posYBits = 0;
            ((RwMatrix *)mtx2)->posXBits = 0;
            ((RwMatrix *)mtx2)->flags |= 0x20003;
            RwMatrixRotate((RwMatrix *)mtx2, &stk.axis.vector, angle, rwCOMBINEPOSTCONCAT);
            {
                u32 k = j;
                u8 *base = resource + k * (s32)sizeof(FldResourceEntry);
                mtx = (u8 *)func_003e9700((RwFrame *)((FldResource *)base)->entries[0].frame);
                stk.trans = ((RwMatrix *)mtx)->pos;
                func_003e42a0(&stk.trans, &stk.trans, (const RwMatrix *)mtx2);
                stk.trans.x += ((Vec3 *)translation)->x;
                stk.trans.y += ((Vec3 *)translation)->y;
                stk.trans.z += ((Vec3 *)translation)->z;
                mdlEffectSetChildPositionVec((void *)((FldResource *)base)->entries[0].effect, (f32 *)&stk.trans);
            }
            func_003e0f40((RwMatrix *)mtx2);
        }
        j += 1;
    }
}
#pragma pop

/* measured: propagation off keeps the named scalar global loads; the scalar pair copy avoids
 * aggregate 64-bit load/store traffic. */
#pragma push
#define COPY_SCALAR_PAIR(dst, src) \
do { \
    s64 copy_s64; \
    f32 copy_f32; \
    copy_s64 = (src).xy; \
    copy_f32 = (src).z; \
    (dst).xy = copy_s64; \
    (dst).z = copy_f32; \
} while (0)
/* Rotate clump frames, entry models and effect Euler angles about the stored axis. */
/* Typed frame/entry fields preserve the packed-axis scalar loads and pointer/handle aliases. */
// FUN_00153300
/* measured: retail's block lifetimes and load order need copy propagation disabled for this
 * function. */
#pragma opt_propagation off
void FldResource_AdvanceAnimations(s8 *resource, f32 angle)
{
    extern void func_003e9d50(s32 a0, void *a1, f32 f12, s32 a3);
    void *ptr;
    struct {
        s64 xy;
        f32 z;
    } axis;
    u16 kind;
    u32 clumpIndex;
    u32 entryIndex;
    u8 *primaryClump;
    u8 *firstAlternateClump;
    u8 *secondAlternateClump;
    u8 *clump;
    u8 *entryCursor;

    ptr = &axis.xy;
    COPY_SCALAR_PAIR(axis, *(typeof(axis) *)D_005EFE38);
    if (!(((FldResource *)resource)->flags & 1)) {
        primaryClump = (u8 *)((FldResource *)resource)->primaryObject;
        if (primaryClump != NULL) {
            func_003e9d50((s32)((RwObject *)primaryClump)->parent, ptr, angle, 2);
        }
        firstAlternateClump = (u8 *)((FldResource *)resource)->alternateObject;
        if (firstAlternateClump != NULL) {
            func_003e9d50((s32)((RwObject *)firstAlternateClump)->parent, &axis.xy, angle, 2);
        }
        secondAlternateClump = (u8 *)((FldResource *)resource)->secondaryObject;
        if (secondAlternateClump != NULL) {
            func_003e9d50((s32)((RwObject *)secondAlternateClump)->parent, &axis.xy, angle, 2);
        }
    }
    clumpIndex = 0;
    goto testClump;
rotateClump:
    clump = (u8 *)((FldResource *)resource)->clumps[clumpIndex];
    if (clump != NULL) {
        func_003e9d50((s32)((RwObject *)clump)->parent, &axis.xy, angle, 2);
    }
    clumpIndex += 1;
testClump:
    if (clumpIndex < ((FldResource *)resource)->clumpCount) {
        goto rotateClump;
    }
    entryIndex = 0;
    goto testEntry;
rotateEntry:
    entryCursor = (u8 *)resource + entryIndex * (s32)sizeof(FldResourceEntry);
    kind = ((FldResource *)entryCursor)->entries[0].type;
    if (kind == 0) {
        goto rotateModel;
    }
    if (kind != 2) {
        goto testEffect;
    }
rotateModel:
    mdlRotateMatrix((void *)(((FldResource *)entryCursor)->entries[0].model), &axis.xy, angle, 2);
    goto nextEntry;
testEffect:
    if (kind != 1) {
        goto nextEntry;
    }
    mdlEffectSetEulerRotation(((FldResource *)entryCursor)->entries[0].effect, 0.0f, angle, 0.0f);
nextEntry:
    ;
    entryIndex += 1;
testEntry:
    if (entryIndex < ((FldResource *)resource)->entryCount) {
        goto rotateEntry;
    }
}
#pragma pop

extern void FldResource_TransformFrames(u8 *resource, u8 *translation, f32 angle);

/* Clone a non-world resource, rotate it by an unsigned number of quarter turns and translate it.
 * Each 24-byte entry is copied as three pairs; the allocation stays 0xAB0 bytes. */
// FUN_001534A0
FldResource *FldResource_CloneRotated(FldResource *src, void *translation, u32 quarterTurns)
{
    FldResource *dst;
    f32 angle;
    u32 i;
    u32 j;
    u8 *destinationCursor;

    angle = 90.0f * (f32)quarterTurns;
    if (src->flags & 1) {
        return NULL;
    }
    chkmemAllocSiteTag(D_005EFC80, 0xA2A);
    dst = (FldResource *)D_008873F4[0](1, 0xAB0, 0x40000);
    dst->flags = src->flags | 2;
    dst->majorId = src->majorId;
    dst->minorId = src->minorId;
    if (src->primaryObject != 0) {
        dst->primaryObject = func_003c0520(src->primaryObject);
        dst->primaryDrawObject = (s32)sdkClumpCreateBuckets((void *)dst->primaryObject);
    }
    if (src->alternateObject != 0) {
        dst->alternateObject = func_003c0520(src->alternateObject);
    }
    if (src->secondaryObject != 0) {
        dst->secondaryObject = func_003c0520(src->secondaryObject);
    }
    dst->clumpCount = src->clumpCount;
    for (i = 0; i < src->clumpCount; i++) {
        s32 clump = ((FldResource *)((u8 *)src + i * 4))->clumps[0];
        if (clump != 0) {
            s32 *clumpSlot;
            destinationCursor = (u8 *)dst + i * 4;
            clumpSlot = (s32 *)&((FldResource *)destinationCursor)->clumps[0];
            *clumpSlot = func_003c0520(clump);
            ((FldResource *)destinationCursor)->drawObjects[0] = (s32)sdkClumpCreateBuckets((void *)*clumpSlot);
        }
    }
    dst->entryCount = src->entryCount;
    for (j = 0; j < src->entryCount; j++) {
        u8 *sourceCursor = (u8 *)src + (s32)j * 24;
        FldResourceEntry *entry = (FldResourceEntry *)&((FldResource *)sourceCursor)->entries[0].type;
        destinationCursor = (u8 *)dst + (s32)j * 24;
        dst->entries[j] = *entry;

        if (entry->type == 0 || entry->type == 2) {
            u8 *sourceCursor = (u8 *)src + j * 24;
            s32 *modelSlot = &dst->entries[j].model;
            *modelSlot = (s32)mdlCloneModelObject((u8 *)(((FldResource *)sourceCursor)->entries[0].model));
            mdlApplyModelMatrix((void *)*modelSlot, func_003e9700((void *)((FldResource *)sourceCursor)->entries[0].frame), 0);
            if (((FldResource *)sourceCursor)->entries[0].flags & 2) {
                ((FldResource *)destinationCursor)->entries[0].flags |= 2;
            }
        } else if (entry->type == 1) {
            ((FldResource *)destinationCursor)->entries[0].effect = (s32)mdlEffectClone((u8 *)(((FldResource *)sourceCursor)->entries[0].effect));
        }
    }
    dst->scale = src->scale;
    FldResource_AdvanceAnimations((s8 *)dst, angle);
    FldResource_TransformFrames((u8 *)dst, translation, angle);
    return dst;
}
