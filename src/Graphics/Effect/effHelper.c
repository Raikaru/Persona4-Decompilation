#include "eff_model_create_init_api.h"
#include "mdl_effect_clone_unique_api.h"
#include "mdl_user_data_count_api.h"
#include "mdl_layer_present_api.h"
#include "mdl_effect_tree_destroy_api.h"
#include "runtime_debug_site_internal.h"
#include "model_motion_internal.h"
/* Whole-file translation unit: src/Graphics/Effect/effHelper.c */

#include "type.h"
#include "effect_instance_internal.h"



void *memcpy(void *dst, const void *src, s32 size);
void *memset(void *dst, s32 value, s32 size);



void mdlEffectDestroyModel(u8 *object);
void *mdlFindOrCreateModelObject(u32 type, u16 id, u32 flags);


extern u8 D_007144F8[];
extern void *(*jtbl_008873E8[])(u32 size, u32 align);
extern void (*jtbl_008873EC[])(void *ptr);

/* Resource header words consumed by the helper constructor. */
typedef struct EffHelperSource {
    u8 pad00[0x0C];
    u16 id;
    u8 pad0E[6];
    s32 dataBytes;
    u8 pad18[4];
    u16 kind;
} EffHelperSource;

/* The model lookup consumes these two halfwords; other model fields are opaque here. */
typedef struct EffHelperModel {
    u8 pad00[0xD4];
    u16 modelId;
    u16 modelVariant;
} EffHelperModel;

typedef struct EffHlpData
{
    u8 raw[0x60];  // 0x00
    s32 mode;      // 0x60
    u8 tail[4];    // 0x64
} EffHlpData;      // 0x68

typedef struct EffHlpWork
{
    u8 zero[0x20];   // 0x00
    f32 alpha;       // 0x20
    s32 lastTex;     // 0x24
    u32 count;       // 0x28
    u8 pad[4];       // 0x2C
    EffHlpData data; // 0x30
    u32 *list;       // 0x98
    u32 *listAlloc;  // 0x9C
    s32 res;         // 0xA0
} EffHlpWork;        // 0xA4

void EffHelperRebindModel(EffHlpWork *work, EffHlpWork *src);

// Allocates a 0xA4-byte helper work block; with a source, copies its 0x68-byte header, loads the model layer, counts its user data and builds the list when the source kind is 6.
// FUN_004AD460
void *EffHelperCreate(void *source)
{
    void *(*const *allocSlot)(u32, u32);
    EffHlpWork *work;
    s32 headerBytes;
    s32 secondaryData;
    u8 *sourceData;
    u32 entryIndex;

    chkmemAllocSiteTag(D_007144F8, 0x1D);
    allocSlot = jtbl_008873E8;
    work = (EffHlpWork *)(*allocSlot)(sizeof(*work), 0x40000);
    if (work == NULL) {
        kAssertFail(D_007144F8, 0x1E);
    }
    memset(work, 0, sizeof(*work));
    work->lastTex = -1;
    work->alpha = 1.0f;
    __asm__ volatile ("sqc2 vf0, 0(%0)" : : "r"(work) : "memory");
    __asm__ volatile ("sqc2 vf0, 16(%0)" : : "r"(work) : "memory");
    if (source == NULL) {
        return work;
    }
    sourceData = mdlEffectResolveRelPtrA(source);
    if (sourceData == NULL) {
        kAssertFail(D_007144F8, 0x2E);
    }
    switch (((EffHelperSource *)source)->id) {
    case 0:
        headerBytes = 0x70;
        memcpy(&work->data, sourceData, sizeof(work->data));
        break;
    default:
        kAssertFail(D_007144F8, 0x38);
        headerBytes = 0;
        break;
    }
    work->res = (s32)mdlEffectCreateUniqueModel(sourceData + headerBytes, ((EffHelperSource *)source)->dataBytes - headerBytes);
    if (work->res == 0) {
        kAssertFail(D_007144F8, 0x40);
    }
    if (mdlLayerIsPresent((void *)(work->res), 0) != 0) {
        if (work->data.mode != 0) {
            mdlDispatchAnimIfPresent((u8*)work->res, 0, 0, 0, 0);
        } else {
            mdlDispatchAnimIfPresent((u8*)work->res, 0, 0, 0, 1);
        }
    }
    work->count = mdlCountIntUserData((void *)(work->res));
    if (work->count == 0) {
        return work;
    }
    secondaryData = (s32)mdlEffectResolveRelPtrB(source);
    if (secondaryData != 0) {
        if (((EffHelperSource *)source)->kind != 6) {
            kAssertFail(D_007144F8, 0x53);
        }
        {
            u32 bytes = work->count * sizeof(*work->list);
            chkmemAllocSiteTag(D_007144F8, 0x57);
            work->listAlloc = (*allocSlot)(bytes, 0x40000);
        }
        if (work->listAlloc == NULL) {
            kAssertFail(D_007144F8, 0x58);
        }
        work->list = work->listAlloc;
        work->list[0] = (u32)mdlEffectBuildFromResource((u8 *)secondaryData);
        for (entryIndex = 1; entryIndex < work->count; entryIndex++) {
            work->list[entryIndex] = (u32)mdlEffectCloneWithNodes((u8 *)work->list[0]);
        }
    }
    return work;
}

// Releases the model layer, the list entries and the block.
// FUN_004AD760
void EffHelperFree(EffHlpWork *work)
{
    u32 entryIndex;

    if (work->res != 0) {
        mdlEffectDestroyModel((u8 *)(work->res));
    }
    if (work->listAlloc != NULL) {
        for (entryIndex = 0; entryIndex < work->count; entryIndex++) {
            mdlEffectDestroyWithNodes((u8 *)(work->list[entryIndex]));
        }
        (*jtbl_008873EC)(work->listAlloc);
    }
    (*jtbl_008873EC)(work);
}

// Creates a helper from source by copying its 0x68-byte header and rebinding its model.
// FUN_004AD810
void *EffHelperClone(void *source)
{
    EffHlpWork *work;

    work = EffHelperCreate(NULL);
    memcpy(&work->data, &((EffHlpWork *)source)->data, sizeof(work->data));
    EffHelperRebindModel(work, (EffHlpWork *)source);
    return work;
}

// Replaces work's model layer with the model object that src's layer names (ids at +0xD4 and +0xD6); asserts that src has a layer.
// FUN_004AD880
void EffHelperRebindModel(EffHlpWork *work, EffHlpWork *src)
{
    u32 entryIndex;

    if (src->res == 0) {
        kAssertFail(D_007144F8, 0x9F);
    }
    if (work->res != 0) {
        mdlEffectDestroyModel((u8 *)(work->res));
    }
    work->res = (s32)mdlFindOrCreateModelObject(((EffHelperModel *)src->res)->modelId,
                                   ((EffHelperModel *)src->res)->modelVariant, 0);
    if (work->res == 0) {
        kAssertFail(D_007144F8, 0xA9);
    }
    EffModelInit((u8 *)(work->res));
    if (mdlLayerIsPresent((void *)(work->res), 0) != 0) {
        if (work->data.mode != 0) {
            mdlDispatchAnimIfPresent((u8*)work->res, 0, 0, 0, 0);
        } else {
            mdlDispatchAnimIfPresent((u8*)work->res, 0, 0, 0, 1);
        }
    }
    work->count = mdlCountIntUserData((void *)(work->res));
    if (src->listAlloc != NULL) {
        if (work->listAlloc != NULL) {
            for (entryIndex = 0; entryIndex < work->count; entryIndex++) {
                mdlEffectDestroyWithNodes((u8 *)(work->list[entryIndex]));
            }
            (*jtbl_008873EC)(work->listAlloc);
        }
        {
            u32 bytes = work->count * sizeof(*work->list);
            chkmemAllocSiteTag(D_007144F8, 0xCB);
            work->listAlloc = (*jtbl_008873E8)(bytes, 0x40000);
        }
        if (work->listAlloc == NULL) {
            kAssertFail(D_007144F8, 0xCC);
        }
        work->list = work->listAlloc;
        for (entryIndex = 0; entryIndex < work->count; entryIndex++) {
            work->list[entryIndex] = (u32)mdlEffectCloneWithNodes((u8 *)src->list[0]);
        }
    }
}
