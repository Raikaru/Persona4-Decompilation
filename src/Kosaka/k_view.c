#include "k_view_fov_api.h"
#include "sdk_lbox_internal.h"
#include "include_asm.h"
#include "type.h"

/* Matches P3FES func_001a4580 (K_View_SetFov). */
typedef struct RwV2d
{
    f32 x;
    f32 y;
} RwV2d;

typedef struct RwCamera
{
    u8 unknown00[0x68];
    RwV2d viewWindow; /* 0x68 */
} RwCamera;

#define DEG_TO_RAD(deg) (fGpffff8084 * (deg) / 180.0f)

extern f32 gPI;
extern f32 fGpffff8084;
extern f32 gAspectRatio;
extern f32 tanf(f32 x);
extern RwCamera* RwCameraSetViewWindow(RwCamera* camera, const RwV2d* viewWindow);

#define RAD_TO_DEG(rad) (gRadToDegFactor * (rad))

extern f32 gRadToDegFactor;
extern f32 atanf(f32 x);

#include "sdk_lbox_work_internal.h"
#include "sdk_lbox_entry_api.h"
extern void strcpy(void* destination, const char* source);


/* Convert vertical FOV degrees to the camera view window using the global aspect ratio. */
// FUN_004577D0
void K_View_SetFov(RwCamera* camera, f32 fov)
{
    RwV2d viewWindow;

    viewWindow.y = tanf(DEG_TO_RAD(fov) / 2.0f);
    viewWindow.x = gAspectRatio * viewWindow.y;

    RwCameraSetViewWindow(camera, &viewWindow);
}


// FUN_00457850
f32 K_View_GetFov(RwCamera* camera)
{
    f32 x;
    RwV2d* viewWindow;

    viewWindow = &camera->viewWindow;

    // Retail calls atanf on the x component and discards the result.
    atanf(viewWindow->x);
    x = atanf(viewWindow->y) * 2.0f;

    return RAD_TO_DEG(x);
}


/* Replace the callback of an existing list-box entry; missing IDs leave the list unchanged. */
// FUN_00470A90
void sdkLboxSetCallback(KwlnTask* task, u32 id, KWindowEntryCallback callback)
{
    SdkLboxEntry* entry;

    entry = (SdkLboxEntry*)sdkLboxFindEntry((u8 *)task, (s32)id);
    if (entry != NULL)
    {
        entry->callback = callback;
    }
}


/* Select text-entry mode, optionally replace its text, and recompute the list-box layout. */
// FUN_00470AD0
void sdkLboxSetText(KwlnTask* task, u32 id, const char* text)
{
    SdkLboxEntry* entry;

    entry = (SdkLboxEntry*)sdkLboxFindEntry((u8 *)task, (s32)id);
    if (entry != NULL)
    {
        entry->type = 1;
        if (text != NULL)
        {
            strcpy(entry->text, text);
        }
        sdkLboxRecalcLayout((u8 *)task);
    }
}
/* Configure an existing integer entry's value, bounds, and flags, then recalculate its layout. */
// FUN_00470B40
void sdkLboxSetIntRange(KwlnTask* task, u32 id, s32 value, s32 minValue,
                   s32 maxValue, s32 flags)
{
    SdkLboxEntry* entry;

    entry = (SdkLboxEntry*)sdkLboxFindEntry((u8 *)task, (s32)id);
    if (entry != NULL)
    {
        entry->type = 3;
        entry->integerValue = value;
        entry->minimum = minValue;
        entry->maximum = maxValue;
        entry->valueFormat = flags;
        sdkLboxRecalcLayout((u8 *)task);
    }
}
/* Return the existing entry's integer storage address, or NULL when the ID is absent. */
// FUN_00470BD0
s32* sdkLboxGetValuePtr(KwlnTask* task, u32 id)
{
    SdkLboxEntry* entry;

    entry = (SdkLboxEntry*)sdkLboxFindEntry((u8 *)task, (s32)id);
    if (entry != NULL)
    {
        goto found;
    }
    return NULL;
found:
    return &entry->integerValue;
}
