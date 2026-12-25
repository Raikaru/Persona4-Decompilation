#include "field_environment_debug_api.h"
#include "field_resource_scene_api.h"
#include "field_filter_task_api.h"
#include "h_cdvd_path_internal.h"
#include "model_clump_color_api.h"
#include "k_view_fov_api.h"
#include "h_cdvd_directory_internal.h"
#include "h_cdvd.h"
#include "h_cdvd_lookup_internal.h"
#include "kwln_task_destroy_internal.h"
#include "member_access.h"
#include "resrc_manager_internal.h"
#include "field_scene_internal.h"
#include "rw_camera_internal.h"
#include "h_cdvd_request_internal.h"
#include "Kosaka/k_fldStep_internal.h"
#include "Kosaka/k_fldResource_internal.h"
#include "field_transition_internal.h"
#include "sdk_task_registration.h"
/* Original translation unit k_fldEnvironment.c (from __FILE__ assert strings). */
#include "type.h"
#include "sdktask.h"

/* The controller allocates 0x14 bytes; the last four words feed filter entry/type/intensity/duration. */
typedef struct FldFilterWork {
    s32 state;
    s32 index;
    s32 type;
    s32 intensity;
    s32 duration;
} FldFilterWork;


extern void fldFilterBeginTransition(s32 , s32 , s32 );
extern void FldFilterSetIndex(s32 );

extern s16 datGetDateIndex(void);
extern u8 datGetTimeSlot(void);
extern s64 calGetDayEntryByPhase(s32 , u32 );
extern u32 datGetFlag(s32 );
extern s32 FldMap_IsCurrentInEitherBand(void);

extern void chkmemAllocSiteTag(const void *file, s32 line);
extern void *(*D_008873F4[])(size_t, size_t, u32);
extern char D_005EFE50[];
extern char D_005EFE68[];
extern s32 FldColorCrossfadeUpdate(u8 *unusedTask);
extern void MT_Scene_CallTaskHook(u8 *task);


extern s32 FldRc_GetLoadSource(void);
extern void strcpy(void *, const char *);
extern void sprintf();
extern void func_00440b68(char *, const char *, s32 );
extern char D_005EFE78[];
extern char D_005EFED0[];
extern char D_005EFE90[];
extern s32 FldMap_IsInBandB();
extern u8 *iGpffff9db0;
extern char iGpffff9e18;
extern char iGpffff9e20;
extern void memcpy(void *, void *, u32 );
extern void memset(void *, s32 , u32 );
#include "kwln_camera_query_internal.h"

extern void func_003e9cb0(void *, void *, s32 );
extern s32 *MT_Scene_GetFrameState(void);
#include "field_camera_api_internal.h"
extern char D_005EFEF0[];

typedef struct CmrVec3 {
    f32 x;
    f32 y;
    f32 z;
} CmrVec3;

/* Fixed versioned file prefix; newer versions append rain/fog descriptors. */
typedef struct FldEnvironmentVector { f32 x, y, z, w; } FldEnvironmentVector;
typedef struct FldEnvironmentRain {
    s32 enabled;
    s32 kind;
    f32 value08, value0c, value10, value14;
    s32 value18, value1c, value20;
} FldEnvironmentRain;
typedef struct FldEnvironmentFog {
    s32 enabled;
    s32 kind;
    f32 value08, value0c, value10;
    s16 value14, value16, value18, value1a;
    s32 value1c;
    u8 parameters[0x18];
} FldEnvironmentFog;
typedef struct FldEnvironmentFile {
    u32 magic;
    s32 version;
    u8 primary, secondary, tertiary, intensity;
    u8 red, green, blue, colorEnabled;
    f32 fogPlane, farPlane, nearPlane;
    FldEnvironmentVector colorValue, colorTarget;
    u8 pad3c[4];
    f32 transform[16];
    FldEnvironmentVector secondaryColor, secondaryTarget;
    f32 secondaryTransform[16];
    FldEnvironmentVector secondaryLight;
    f32 secondaryLightMatrix[16];
    CmrVec3 clumpVector;
    FldEnvironmentVector primaryColor, primaryTarget;
    u8 pad15c[4];
    f32 primaryTransform[16];
    FldEnvironmentVector primaryLight;
    f32 primaryLightMatrix[16];
    CmrVec3 clumpScale;
    u8 overrideRed, overrideGreen, overrideBlue, overrideEnabled;
    f32 skyDistance;
    FldEnvironmentRain rain[4];
    FldEnvironmentFog fog[4];
    f32 mipmapK, mipmapFixed;
} FldEnvironmentFile;

/* Camera file versions append slot ids/vectors and a second matrix. */
typedef struct FldCameraFile {
    u32 magic;
    s32 version;
    f32 fieldOfView;
    u8 pad0c[4];
    f32 cameraMatrix[16];
    u16 curve;
    u8 pad52[2];
    CmrVec3 viewOffset;
    f32 viewDistance, followHeight;
    s8 slotIds[32];
    CmrVec3 slotVectors[32];
    u8 pad208[8];
    f32 slotMatrix[16];
} FldCameraFile;

/* Scalar-pair copies step through matrices eight bytes at a time. */
typedef struct FldEnvironmentMatrixPair { s32 first, second; } FldEnvironmentMatrixPair;
typedef char FldEnvironmentFileSize[sizeof(FldEnvironmentFile) == 0x37C ? 1 : -1];
typedef char FldCameraFileSize[sizeof(FldCameraFile) == 0x250 ? 1 : -1];


extern s32 FldStepEntry(void);
/* Return the active step record's environment state, or the supplied state when no step record
 * exists. */
static inline s32 fldEnvironmentEventState(s32 state)
{
    u8 *entry;

    entry = (u8 *)FldStepEntry();
    if (entry == NULL) {
        return state;
    }
    state = ((FldStepRecord *)entry)->environmentState;
    return state;
}
/* Create a filter controller with default blend type and intensity. */
// FUN_00153A60
s32 FldFilterCreate(s32 parent) {
    u8 *p;
    s32 result;

    chkmemAllocSiteTag(&D_005EFE50[0], 0x58);
    p = D_008873F4[0](1, sizeof(FldFilterWork), 0x40000);
    if (p == NULL) {
        return 0;
    }
    result = (s32)kwlnTaskCreateChild((void *)(parent), (const void *)(&D_005EFE68[0]), 0xF, 0, 0, FldColorCrossfadeUpdate, MT_Scene_CallTaskHook, (u8 *)(p));
    ((FldFilterWork *)p)->type = 1;
    ((FldFilterWork *)p)->intensity = 0xC8;
    return result;
}

/* Select the filter entry and restart the configured transition. */
// FUN_00153B20
void FldFilterSetPrimary(u8 *task, s32 value) {
    u8 *p = (u8 *)((SdkTask *)task)->work;

    ((FldFilterWork *)p)->index = value;
    fldFilterBeginTransition(value, ((FldFilterWork *)p)->type, ((FldFilterWork *)p)->duration);
}

/* Set the filter render type and restart the configured transition. */
// FUN_00153B60
void FldFilterSetSecondary(u8 *task, s32 value)
{
    u8 *work;

    work = (u8 *)((SdkTask *)task)->work;
    ((FldFilterWork *)work)->type = value;
    fldFilterBeginTransition(((FldFilterWork *)work)->index, value, ((FldFilterWork *)work)->duration);
}

/* Set the crossfade duration and restart the transition. */
// FUN_00153B90
void FldFilterSetTertiary(u8 *task, s32 value)
{
    u8 *work;

    work = (u8 *)((SdkTask *)task)->work;
    ((FldFilterWork *)work)->duration = value;
    fldFilterBeginTransition(((FldFilterWork *)work)->index, ((FldFilterWork *)work)->type, value);
}

/* Update the controller intensity and the active global color multiplier. */
// FUN_00153BD0
void FldFilterSetIntensity(u8 *task, s32 value)
{
    u8 *work;

    work = (u8 *)((SdkTask *)task)->work;
    ((FldFilterWork *)work)->intensity = value;
    FldFilterSetIndex(value);
}

/* Request the environment file for the current field and room, accounting for shared field ranges. */
// FUN_00153C00
s32 FldEnvOpenFile(s32 room) {
    char directory[0x80];
    char path[0x80];
    s32 g;

    if (MEMBER(s32, iGpffff9db0, FieldSceneState, field.value) == -1) {
        return 0;
    }
    if (FldRc_GetLoadSource() == 0) {
        strcpy(&directory, D_005EFE78);
        if (FldMap_IsInBandB(MEMBER(u16, iGpffff9db0, FieldSceneState, field.half[0]), room & 0xFFFF) != 0) {
            sprintf(&path, D_005EFE90, MEMBER(s32, iGpffff9db0, FieldSceneState, field.value) - 0x14, room);
        } else {
            sprintf(&path, D_005EFE90, MEMBER(s32, iGpffff9db0, FieldSceneState, field.value), room);
        }
        g = MEMBER(s32, iGpffff9db0, FieldSceneState, field.value);
        if ((g >= 0x33) && (g < 0x3B)) {
            sprintf(&path, D_005EFE90, g - 0x1E, 0);
        }
        if (H_Cdvd_FileExists((const char *)(&path)) == 0) {
            return 0;
        }
        func_00440b68(&iGpffff9e18, D_005EFE50, 0x1A1);
        return (s32)H_Cdvd_AcquireDirectory((u8 *)(&path), 0);
    }
    return 1;
}

/* Install the versioned environment colors, lighting, fog, rain and mipmap parameters. */
// FUN_00153D60
#pragma push
/* measured: retail hoists loop-invariant loads in FldEnvironmentLoad; typed access and block-scoped
 * lifetimes alone do not reproduce it. */
#pragma opt_loop_invariants on
s32 FldEnvironmentLoad(u8 *file, s32 room)
{
    extern u8 *MT_Scene_GetResListHead(s32 resourceType);
    extern void resrcMngSetEnvPrimary(s32 value);
    extern void resrcMngSetEnvSecondary(s32 value);
    extern void resrcMngSetEnvTertiary(s32 value);
    extern void resrcMngSetEnvIntensity(s32 value);
    extern u8 *resrcMngGetColorValue(void);
    extern u8 *resrcMngGetColorTarget(void);
    extern u8 *resrcMngGetTransform(void);
    extern s32 FldRainTaskCreate(u8 *file, s32 room, f32 , f32 , f32 , f32 , s32 , s32 , s32 );
    extern s32 FldFogTaskCreate(s32 file, s32 room, f32 , f32 , f32 , s16 , s16 , s16 , s16 , s32 , u8 *);
    extern void FldMipmapSetFloatParam(f32 mipmapK);
    extern void FldMipmapSetFixedParam(f32 value);
    extern u8 *func_003e8180(u8 *file, f32 room);
    extern u8 *func_003e81c0(u8 *file, f32 room);
    extern void kwlnSetColorRgba(u8 file, u8 room, u8 , u8 );
    /* Measured: the signed-byte owner declaration changes the caller transfer. */
    extern void kwlnSetColorBytes(u8 file, u8 room, u8 , u8 );
    extern void FldRc_SetClumpVector(void *object, void *scale);

    extern char D_005EFEB0[];
    extern s32 iGpffffba48;
    extern u8 iGpffffba4c;
    extern u8 iGpffffba50;
    extern u8 iGpffffba54;
    extern u8 iGpffffba58;
    extern u8 iGpffffba5c;
    extern u8 iGpffffba60;
    extern u8 iGpffffba64;
    extern u8 iGpffffba68;
    extern f32 iGpffffba6c;
    typedef FldEnvironmentVector F4;
    s32 lookupSize;
    char path[0x4C];
    u8 *data;
    u8 *primaryLight;
    u8 *secondaryLight;
    f32 fogDistance;

    if (file == NULL) {
        return 1;
    }
    if ((FldRc_GetLoadSource() == 0) && ((s32)H_Cdvd_IsFileLoaded((struct HCdvd *)(file)) == 0)) {
        return 0;
    }
    if (FldRc_GetLoadSource() == 0) {
        data = (u8 *)((HCdvdRequest *)(file))->data;
    } else {
        sprintf(&path, D_005EFEB0, MEMBER(s32, iGpffff9db0, FieldSceneState, field.value), room);
        if (FldMap_IsInBandB(MEMBER(u16, iGpffff9db0, FieldSceneState, field.half[0]), room & 0xFFFF) != 0) {
            sprintf(&path, D_005EFEB0, MEMBER(s32, iGpffff9db0, FieldSceneState, field.value) - 0x14, room);
        }
        {
            s32 g = MEMBER(s32, iGpffff9db0, FieldSceneState, field.value);
            if ((g >= 0x33) && (g < 0x3B)) {
                sprintf(&path, D_005EFEB0, g - 0x1E, 0);
            }
        }
        data = (u8 *)H_Cdvd_LookupRequest((s32)&path, &lookupSize);
        if (data == NULL) {
            return 1;
        }
        if (data == NULL) {
            kAssertFailMsg(D_005EFE50, 0x1E3, (const char *)&iGpffff9e20, &path);
        }
    }
    primaryLight = MT_Scene_GetResListHead(4);
    secondaryLight = MT_Scene_GetResListHead(5);
    resrcMngSetEnvPrimary(((FldEnvironmentFile *)(data))->primary);
    resrcMngSetEnvSecondary(((FldEnvironmentFile *)(data))->secondary);
    resrcMngSetEnvTertiary(((FldEnvironmentFile *)(data))->tertiary);
    resrcMngSetEnvIntensity(((FldEnvironmentFile *)(data))->intensity);
    if (((FldEnvironmentFile *)(data))->colorEnabled == 1) {
        iGpffffba48 = 1;
    } else {
        iGpffffba48 = 0;
    }
    iGpffffba4c = ((FldEnvironmentFile *)(data))->red;
    iGpffffba50 = ((FldEnvironmentFile *)(data))->green;
    iGpffffba54 = ((FldEnvironmentFile *)(data))->blue;
    iGpffffba58 = 0;
    iGpffffba5c = ((FldEnvironmentFile *)(data))->red;
    iGpffffba60 = ((FldEnvironmentFile *)(data))->green;
    iGpffffba64 = ((FldEnvironmentFile *)(data))->blue;
    iGpffffba68 = 0;
    kwlnSetColorRgba(((FldEnvironmentFile *)(data))->red, ((FldEnvironmentFile *)(data))->green, ((FldEnvironmentFile *)(data))->blue, 0);
    kwlnSetColorBytes(MEMBER(u8, data, FldEnvironmentFile, red), MEMBER(u8, data, FldEnvironmentFile, green), MEMBER(u8, data, FldEnvironmentFile, blue), 0);
    func_003e81c0((u8 *)kwlnGetCamera(), ((FldEnvironmentFile *)(data))->farPlane);
    fogDistance = ((FldEnvironmentFile *)(data))->fogPlane;
    ((RwCamera *)(kwlnGetCamera()))->fogPlane = fogDistance;
    kwlnGetCamera();
    if ((u32)((FldEnvironmentFile *)(data))->version > 0x10003U) {
        if (((FldEnvironmentFile *)(data))->nearPlane > 1.0f) {
            func_003e8180((u8 *)kwlnGetCamera(), ((FldEnvironmentFile *)(data))->nearPlane);
        }
        if (MEMBER(f32, data, FldEnvironmentFile, nearPlane) == 50.0f) {
            func_003e8180((u8 *)kwlnGetCamera(), 100.0f);
        }
        if (((FldEnvironmentFile *)(data))->overrideEnabled == 0xFF) {
            kwlnSetColorRgba(((FldEnvironmentFile *)(data))->overrideRed, ((FldEnvironmentFile *)(data))->overrideGreen, ((FldEnvironmentFile *)(data))->overrideBlue, 0);
            kwlnSetColorBytes(MEMBER(u8, data, FldEnvironmentFile, overrideRed), MEMBER(u8, data, FldEnvironmentFile, overrideGreen), MEMBER(u8, data, FldEnvironmentFile, overrideBlue), 0);
        }
    }
    if ((u32)MEMBER(s32, data, FldEnvironmentFile, version) > 0x10004U) {
        iGpffffba6c = ((FldEnvironmentFile *)(data))->skyDistance;
    } else {
        iGpffffba6c = MEMBER(f32, data, FldEnvironmentFile, farPlane);
    }
    {
        u8 *dst = resrcMngGetColorValue();
        *(F4 *)dst = ((FldEnvironmentFile *)(data))->colorValue;
    }
    {
        u8 *dst = resrcMngGetColorTarget();
        *(F4 *)dst = ((FldEnvironmentFile *)(data))->colorTarget;
    }
    {
        u8 *dst = resrcMngGetTransform();
        s32 *src = (s32 *)(data + MEMBER_OFFSET(FldEnvironmentFile, transform));
        s32 count = 8;
        s32 first;
        s32 second;
        do {
            first = src[0];
            second = src[1];
            src += 2;
            count--;
            *(s32 *)dst = first;
            ((FldEnvironmentMatrixPair *)(dst))->second = second;
            dst += 8;
        } while (count > 0);
    }
    if (secondaryLight != NULL) {
        *(F4 *)&((ResrcRecord *)(secondaryLight))->lightColor = ((FldEnvironmentFile *)(data))->secondaryColor;
        *(F4 *)&((ResrcRecord *)(secondaryLight))->lightTarget = ((FldEnvironmentFile *)(data))->secondaryTarget;
        {
            s32 *src = (s32 *)(data + MEMBER_OFFSET(FldEnvironmentFile, secondaryTransform));
            u8 *dst = secondaryLight + MEMBER_OFFSET(ResrcRecord, lightTransform);
            s32 count = 8;
            s32 first;
            s32 second;
            do {
                first = src[0];
                second = src[1];
                src += 2;
                count--;
                *(s32 *)dst = first;
                ((FldEnvironmentMatrixPair *)(dst))->second = second;
                dst += 8;
            } while (count > 0);
        }
        *(F4 *)&((ResrcRecord *)(secondaryLight))->lightValue = ((FldEnvironmentFile *)(data))->secondaryLight;
        {
            s32 *src = (s32 *)(data + MEMBER_OFFSET(FldEnvironmentFile, secondaryLightMatrix));
            u8 *dst = secondaryLight + MEMBER_OFFSET(ResrcRecord, lightMatrix);
            s32 count = 8;
            s32 first;
            s32 second;
            do {
                first = src[0];
                second = src[1];
                src += 2;
                count--;
                *(s32 *)dst = first;
                ((FldEnvironmentMatrixPair *)(dst))->second = second;
                dst += 8;
            } while (count > 0);
        }
        if ((u32)MEMBER(s32, data, FldEnvironmentFile, version) > 0x10002U) {
            *(CmrVec3 *)&((ResrcRecord *)(secondaryLight))->lightScale = ((FldEnvironmentFile *)(data))->clumpScale;
        }
    }
    if ((u32)MEMBER(s32, data, FldEnvironmentFile, version) > 0x10000U) {
        s32 i;
        for (i = 0; i < ((FieldSceneState *)(iGpffff9db0))->templateCount; i++) {
            *(CmrVec3 *)&((FldResource *)(((u8 **)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, templates) / (s32)sizeof(u8 *)]))->scale = ((FldEnvironmentFile *)(data))->clumpVector;
            MT_Scene_SetResVector(((u8 **)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, templates) / (s32)sizeof(u8 *)], (s32)(((u8 **)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, templates) / (s32)sizeof(u8 *)] + MEMBER_OFFSET(FldResource, scale)));
        }
    }
    if (((u32)MEMBER(s32, data, FldEnvironmentFile, version) > 0x10001U) && (primaryLight != NULL)) {
        *(F4 *)&((ResrcRecord *)(primaryLight))->lightColor = ((FldEnvironmentFile *)(data))->primaryColor;
        *(F4 *)&((ResrcRecord *)(primaryLight))->lightTarget = ((FldEnvironmentFile *)(data))->primaryTarget;
        {
            s32 *src = (s32 *)(data + MEMBER_OFFSET(FldEnvironmentFile, primaryTransform));
            u8 *dst = primaryLight + MEMBER_OFFSET(ResrcRecord, lightTransform);
            s32 count = 8;
            s32 first;
            s32 second;
            do {
                first = src[0];
                second = src[1];
                src += 2;
                count--;
                *(s32 *)dst = first;
                ((FldEnvironmentMatrixPair *)(dst))->second = second;
                dst += 8;
            } while (count > 0);
        }
        *(F4 *)&((ResrcRecord *)(primaryLight))->lightValue = ((FldEnvironmentFile *)(data))->primaryLight;
        {
            s32 *src = (s32 *)(data + MEMBER_OFFSET(FldEnvironmentFile, primaryLightMatrix));
            u8 *dst = primaryLight + MEMBER_OFFSET(ResrcRecord, lightMatrix);
            s32 count = 8;
            s32 first;
            s32 second;
            do {
                first = src[0];
                second = src[1];
                src += 2;
                count--;
                *(s32 *)dst = first;
                ((FldEnvironmentMatrixPair *)(dst))->second = second;
                dst += 8;
            } while (count > 0);
        }
        if ((u32)MEMBER(s32, data, FldEnvironmentFile, version) > 0x10002U) {
            *(CmrVec3 *)&((ResrcRecord *)(primaryLight))->lightScale = ((FldEnvironmentFile *)(data))->clumpScale;
        }
    }
    if ((u32)MEMBER(s32, data, FldEnvironmentFile, version) > 0x10002U) {
        u8 *characterResource = MT_Scene_GetResListHead(1);
        u8 *npcResource = MT_Scene_GetResListHead(3);
        s32 i;
        for (i = 0; i < ((FieldSceneState *)(iGpffff9db0))->templateCount; i++) {
            u8 *base = (u8 *)((FieldSceneState *)(iGpffff9db0 + i * (s32)sizeof(FieldSceneTemplateResource)))->templates[0].resource;
            *(CmrVec3 *)&((FldResource *)(base))->clumpScale = ((FldEnvironmentFile *)(data))->clumpScale;
        }
        while (characterResource != NULL) {
            FldRc_SetClumpVector(mdlGetClump((void *)(((ResrcRecord *)(characterResource))->modelHandle164Value)), data + MEMBER_OFFSET(FldEnvironmentFile, clumpScale));
            characterResource = (u8 *)((ResrcRecord *)(characterResource))->next;
        }
        while (npcResource != NULL) {
            if ((((ResrcRecord *)(npcResource))->unk28 & 0x10000000) != 0) {
                FldRc_SetClumpVector(mdlGetClump((void *)(((ResrcRecord *)(npcResource))->modelHandle164Value)), data + MEMBER_OFFSET(FldEnvironmentFile, clumpScale));
            }
            npcResource = (u8 *)((ResrcRecord *)(npcResource))->next;
        }
    }
    if ((u32)MEMBER(s32, data, FldEnvironmentFile, version) > 0x10005U) {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (((s32 *)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, primaryTasks) / (s32)sizeof(s32)] != 0) {
                kwlnTaskDestroyWithHierarchy((struct KwlnTask *)((void *)((s32 *)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, primaryTasks) / (s32)sizeof(s32)]));
                ((s32 *)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, primaryTasks) / (s32)sizeof(s32)] = 0;
            }
            {
                u8 *p = data + i * (s32)sizeof(FldEnvironmentRain);
                if (((FldEnvironmentFile *)(p))->rain[0].enabled != 0) {
                    ((s32 *)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, primaryTasks) / (s32)sizeof(s32)] = FldRainTaskCreate(0, ((FldEnvironmentFile *)(p))->rain[0].kind, ((FldEnvironmentFile *)(p))->rain[0].value08, ((FldEnvironmentFile *)(p))->rain[0].value0c, ((FldEnvironmentFile *)(p))->rain[0].value10, ((FldEnvironmentFile *)(p))->rain[0].value14, ((FldEnvironmentFile *)(p))->rain[0].value18, ((FldEnvironmentFile *)(p))->rain[0].value1c, ((FldEnvironmentFile *)(p))->rain[0].value20);
                }
            }
        }
    }
    if ((u32)MEMBER(s32, data, FldEnvironmentFile, version) > 0x10006U) {
        s32 i;
        for (i = 0; i < 4; i++) {
            if (((s32 *)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, secondaryTasks) / (s32)sizeof(s32)] != 0) {
                kwlnTaskDestroyWithHierarchy((struct KwlnTask *)((void *)((s32 *)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, secondaryTasks) / (s32)sizeof(s32)]));
                ((s32 *)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, secondaryTasks) / (s32)sizeof(s32)] = 0;
            }
            {
                u8 *p = data + i * (s32)sizeof(FldEnvironmentFog);
                if (((FldEnvironmentFile *)(p))->fog[0].enabled != 0) {
                    ((s32 *)iGpffff9db0)[i + MEMBER_OFFSET(FieldSceneState, secondaryTasks) / (s32)sizeof(s32)] = FldFogTaskCreate(0, ((FldEnvironmentFile *)(p))->fog[0].kind, ((FldEnvironmentFile *)(p))->fog[0].value08, ((FldEnvironmentFile *)(p))->fog[0].value0c, ((FldEnvironmentFile *)(p))->fog[0].value10, ((FldEnvironmentFile *)(p))->fog[0].value14, ((FldEnvironmentFile *)(p))->fog[0].value16, ((FldEnvironmentFile *)(p))->fog[0].value18, ((FldEnvironmentFile *)(p))->fog[0].value1a, ((FldEnvironmentFile *)(p))->fog[0].value1c, p + MEMBER_OFFSET(FldEnvironmentFile, fog[0].parameters));
                }
            }
        }
    }
    if ((u32)MEMBER(s32, data, FldEnvironmentFile, version) > 0x10007U) {
        FldMipmapSetFloatParam(((FldEnvironmentFile *)(data))->mipmapK);
        FldMipmapSetFixedParam(((FldEnvironmentFile *)(data))->mipmapFixed);
    }
    if (FldRc_GetLoadSource() == 0) {
        H_Cdvd_Destroy((struct HCdvd *)(file));
    }
    return 1;
}

#pragma pop
/* Resolve the environment state using the current calendar condition. */
// FUN_001546A0
s32 FldEnvStateFromCalendar(s32 fieldKind, s32 baseState)
{
    return FldEnvResolveState(fieldKind, baseState, (s8)calGetDayEntryByPhase(datGetDateIndex(), datGetTimeSlot() & 0xFF));
}

/* Combine field-specific base-state rules with time-slot and calendar-condition offsets. */
// FUN_00154720
s32 FldEnvResolveState(s32 fieldKind, s32 baseState, s32 condition)
{
    s32 environmentState;
    s32 period;
    s32 result;
    s32 state;
    s32 kind;
    s32 currentPeriod;

    state = (u16)baseState;
    environmentState = state;
    currentPeriod = datGetTimeSlot() & 0xFF;
    kind = (u16)fieldKind;
    if (kind == 0x1C && state == 2) {
        if (datGetFlag(0xF52) == 1) {
            result = 3;
        } else {
            result = 2;
        }
        return result;
    }
    if (kind >= 0x14 && kind < 0x28) {
        return state;
    }
    if ((kind < 0x14 || kind >= 0x28) && FldMap_IsCurrentInEitherBand() == 1) {
        return fldEnvironmentEventState(state);
    }
    /* Only kind 6 clamps the base state; default preserves it. */
    switch (kind) {
    case 4:
        return state;
    case 6:
        if (state < 6) {
            environmentState = 1;
        }
        break;
    case 7:
        if (state != 1) {
            environmentState = 2;
        }
        break;
    case 8:
        if (state == 2) {
            environmentState = 1;
        }
        if ((s32)environmentState > 2 && (s32)environmentState <= 8) {
            return environmentState;
        }
        break;
    case 9:
        if (state != 1 && state != 4) {
            return state;
        }
        break;
    case 10:
        if (state == 4) {
            environmentState = 3;
        }
        break;
    case 11:
        if (state == 2) {
            return state;
        }
        break;
    case 12:
        if (state == 4) {
            return state;
        }
        break;
    case 13:
        if (state != 8) {
            return state;
        }
        break;
    case 14:
    case 15:
    case 16:
        return state;
    case 17:
        if (state == 2) {
            environmentState = 1;
        }
        break;
    default:
        break;
    }
    if (datGetFlag(0x8A) == 1 &&
        (((kind != 7 || state != 2) && (kind != 7 || state != 3)) ||
         (currentPeriod & 0xFF) != 5)) {
        switch (condition) {
        case 0:
        case 2:
            environmentState += 0x320;
            break;
        case 1:
        case 3:
        case 4:
            environmentState += 0x384;
            break;
        }
    } else {
        switch (condition) {
        case 0:
            period = currentPeriod & 0xFF;
            if (period < 4) {
                break;
            }
            if (period < 5) {
                environmentState += 0x64;
            } else if (period == 5) {
                environmentState += 0xC8;
            }
            break;
        case 2:
            period = currentPeriod & 0xFF;
            if (period < 5) {
                environmentState += 0x190;
            } else if (period == 5) {
                environmentState += 0x1F4;
            }
            break;
        case 1:
        case 3:
        case 4:
            period = currentPeriod & 0xFF;
            if (period < 5) {
                environmentState += 0x258;
            } else if (period == 5) {
                environmentState += 0x2BC;
            }
            break;
        }
    }
    return environmentState;
}

/* Request the current field/room camera file when loading from disc. */
/* The scene-global root is not a camera record; its first two words supply field and room for the path. */
// FUN_00154B10
s32 FldCamOpenFile(void) {
    char directory[0x80];
    char path[0x80];

    if (MEMBER(s32, iGpffff9db0, FieldSceneState, field.value) == -1) {
        return 0;
    }
    if (FldRc_GetLoadSource() == 0) {
        strcpy(&directory, D_005EFE78);
        sprintf(&path, D_005EFED0, ((FieldSceneState *)(iGpffff9db0))->field.value, ((FieldSceneState *)(iGpffff9db0))->room.value);
        if (H_Cdvd_FileExists((const char *)(&path)) == 0) {
            return 0;
        }
        func_00440b68(&iGpffff9e18, D_005EFE50, 0x571);
        return (s32)H_Cdvd_AcquireDirectory((u8 *)(&path), 0);
    }
    return 1;
}

/* Read a versioned camera record into caller outputs or apply it directly to the active field
 * camera. Scalar-pair copies keep the original transfer order. */
// FUN_00154BE0
s32 FldCamReadRecord(u8 *file, u8 *cameraMatrixOut, u8 *slotMatrixOut, f32 *fovOut, s32 *curveOut,
                  u8 *viewOffsetOut, f32 *viewDistanceOut, f32 *cameraValueOut, s32 *slotIdsOut, s32 *slotVectorsOut)
{
    FldCameraFile *slotRecord;
    s32 lookupSize;
    char path[0x4C];
    u8 *data;

    if (file == 0) {
        return 1;
    }
    if ((FldRc_GetLoadSource() == 0) && ((s32)H_Cdvd_IsFileLoaded((struct HCdvd *)(file)) == 0)) {
        return 0;
    }
    if (FldRc_GetLoadSource() == 0) {
        data = (u8 *)((HCdvdRequest *)(file))->data;
    } else {
        sprintf(&path, D_005EFEF0,
                      MEMBER(s32, iGpffff9db0, FieldSceneState, field.value), ((FieldSceneState *)(iGpffff9db0))->room.value);
        data = (u8 *)H_Cdvd_LookupRequest((s32)&path, &lookupSize);
        if (data == 0) {
            return 1;
        }
        if (data == 0) {
            kAssertFailMsg(D_005EFE50, 0x5A1, (const char *)&iGpffff9e20, &path);
        }
    }
    if (cameraMatrixOut != 0) {
        s32 *src;
        s32 count;
        s32 first;
        s32 second;

        src = (s32 *)(data + MEMBER_OFFSET(FldCameraFile, cameraMatrix));
        count = 8;
        do {
            first = src[0];
            second = src[1];
            src += 2;
            count--;
            *(s32 *)cameraMatrixOut = first;
            ((FldEnvironmentMatrixPair *)(cameraMatrixOut))->second = second;
            cameraMatrixOut += 8;
        } while (count > 0);
        *fovOut = ((FldCameraFile *)(data))->fieldOfView;
        *curveOut = ((FldCameraFile *)(data))->curve;
        *(CmrVec3 *)viewOffsetOut = ((FldCameraFile *)(data))->viewOffset;
        *viewDistanceOut = ((FldCameraFile *)(data))->viewDistance;
        *cameraValueOut = ((FldCameraFile *)(data))->followHeight;
        if (((FldCameraFile *)(data))->version > 0x10000U) {
            memcpy(slotIdsOut, data + MEMBER_OFFSET(FldCameraFile, slotIds), sizeof(((FldCameraFile *)data)->slotIds));
            memcpy(slotVectorsOut, data + MEMBER_OFFSET(FldCameraFile, slotVectors), sizeof(((FldCameraFile *)data)->slotVectors));
        } else {
            memset(slotIdsOut, 0, sizeof(((FldCameraFile *)data)->slotIds));
            memset(slotVectorsOut, 0, sizeof(((FldCameraFile *)data)->slotVectors));
        }
        if (MEMBER(u32, data, FldCameraFile, version) > 0x10001U) {
            src = (s32 *)(data + MEMBER_OFFSET(FldCameraFile, slotMatrix));
            count = 8;
            do {
                first = src[0];
                second = src[1];
                src += 2;
                count--;
                *(s32 *)slotMatrixOut = first;
                ((FldEnvironmentMatrixPair *)(slotMatrixOut))->second = second;
                slotMatrixOut += 8;
            } while (count > 0);
        } else {
            ((RwMatrixTag *)(slotMatrixOut))->at.z = 1.0f;
            ((RwMatrixTag *)(slotMatrixOut))->up.y = 1.0f;
            ((RwMatrixTag *)(slotMatrixOut))->right.x = 1.0f;
            ((RwMatrixTag *)(slotMatrixOut))->up.x = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->right.z = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->right.y = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->at.y = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->at.x = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->up.z = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->pos.z = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->pos.y = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->pos.x = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->flags |= 0x20003;
        }
    } else {
        s32 i;
        s16 id;
        s32 *src;
        s32 count;
        u8 *dst;
        s32 first;
        s32 second;

        K_View_SetFov((struct RwCamera *)kwlnGetCamera(), ((FldCameraFile *)(data))->fieldOfView);
        func_003e9cb0((void *)(s32)((RwCamera *)(kwlnGetCamera()))->object.object.parent,
                      data + MEMBER_OFFSET(FldCameraFile, cameraMatrix), 0);
        FldCameraAdvanceCurve((u8 *)MT_Scene_GetFrameState()[1], ((FldCameraFile *)(data))->curve);
        FldFrame_SetViewOffset((u8 *)MT_Scene_GetFrameState()[1], data + MEMBER_OFFSET(FldCameraFile, viewOffset));
        FldFrame_SetViewDistance((u8 *)MT_Scene_GetFrameState()[1], ((FldCameraFile *)(data))->viewDistance);
        fldCameraSetFollowHeight((u8 *)MT_Scene_GetFrameState()[1], ((FldCameraFile *)(data))->followHeight);
        for (i = 0; i < 0x20; i++) {
            id = ((slotRecord = (FldCameraFile *)(data + i))->slotIds[0]);
            if (id <= -1) {
                goto CMR_loop_skip;
            }
            FldFrame_SetSlotVector((u8 *)MT_Scene_GetFrameState()[1], id,
                          (RwV3d *)(data + i * (s32)sizeof(CmrVec3) + MEMBER_OFFSET(FldCameraFile, slotVectors)));
CMR_loop_skip:
            ;
        }
        if ((u32)((FldCameraFile *)(data))->version < 0x10002U) {
            ((RwMatrixTag *)(slotMatrixOut))->at.z = 1.0f;
            ((RwMatrixTag *)(slotMatrixOut))->up.y = 1.0f;
            ((RwMatrixTag *)(slotMatrixOut))->right.x = 1.0f;
            ((RwMatrixTag *)(slotMatrixOut))->up.x = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->right.z = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->right.y = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->at.y = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->at.x = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->up.z = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->pos.z = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->pos.y = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->pos.x = 0.0f;
            ((RwMatrixTag *)(slotMatrixOut))->flags |= 0x20003;
        }
        dst = (u8 *)FldFrame_GetSlotBuffer((u8 *)MT_Scene_GetFrameState()[1]);
        src = (s32 *)(data + MEMBER_OFFSET(FldCameraFile, slotMatrix));
        count = 8;
        do {
            first = src[0];
            second = src[1];
            src += 2;
            count--;
            *(s32 *)dst = first;
            ((FldEnvironmentMatrixPair *)(dst))->second = second;
            dst += 8;
        } while (count > 0);
        FldCameraUpdateLookAt((u8 *)MT_Scene_GetFrameState()[1]);
    }
    if (FldRc_GetLoadSource() == 0) {
        H_Cdvd_Destroy((struct HCdvd *)(file));
    }
    return 1;
}

