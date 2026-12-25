#include "camp_menu_selection_api.h"
#include "sdk_sprite_lookup_internal.h"
#include "runtime_debug_site_internal.h"
/* Whole-file translation unit: src/Camp/cmpSystem.c */
/* Original filename recovered from embedded __FILE__ strings. */
#include "type.h"
#include "sdk_sprite_node_internal.h"
#include "radar_menu_internal.h"
#include "member_access.h"
#include "nm_message_window_api_internal.h"

extern char D_005E57F0[];
extern char D_005E5810[];
extern char D_005E5830[];
extern char D_005E5850[];
extern u8 D_0064A790[];
extern u8 D_0064D460[];
extern u8 D_0064D6B0[];
extern u8 D_0064D900[];
extern u8 D_0064DB50[];
extern u8 D_0064DDA0[];
extern u8 D_0064DFF0[];
extern u8 D_0064E240[];
extern char D_0064E270[];

s32 datCommunityDefaultSetting(void);
void memset(void *, s32, s32);

s32 cmpSystemSetMode(u8 *, u32);

typedef struct {
    f32 x, y;
    u8 alpha;
    u8 pad09[3];
    s32 startFrame, endFrame;
} CmpSystemLayoutRow;
/* The same work is initialized here and consumed by cmpSystemMenuUpdate,
 * cmpSystemMenuRelease and radarStepBarWave. Keep the allocation and motion
 * record extents tied to its shared definition. */
typedef char RadarMenuWorkSize[sizeof(RadarMenuWork) == 0x708 ? 1 : -1];
typedef char CmpSystemLayoutRowSize[sizeof(CmpSystemLayoutRow) == 0x14 ? 1 : -1];

// FUN_0035F5B0
/* Initialize the system menu, its 29 motion records, sprites and message window. measured: retail
 * hoists the D_0064D6B0 base and the stored constant 3 out of the loops. */
#pragma opt_loop_invariants on
void cmpSystemMenuInit(u8 *work)
{
    void *itemResource;
    void *menuResource;
    void *footerResource;
    void *extraResource;
    s32 *slot;
    s16 spriteIndex;
    s16 selectionIndex;
    s16 tabIndex;
    s16 motionIndex;
    s16 barIndex;
    u8 spriteId;
    u8 *p;
    u8 *src;

    memset(work, 0, sizeof(RadarMenuWork));
    ((RadarMenuWork *)work)->x.s = 0;
    ((RadarMenuWork *)work)->y.s = 0;
    ((RadarMenuWork *)work)->alpha = 0xFF;
    ((RadarMenuWork *)work)->mode.s = -1;
    ((RadarMenuWork *)work)->state = 0;
    for (selectionIndex = 0; selectionIndex < 3; selectionIndex++) {
        ((RadarMenuWork *)work)->selection[selectionIndex] = 0;
    }
    ((RadarMenuWork *)work)->cursorX.f = 0x12F;
    ((RadarMenuWork *)work)->cursorY.s = 0x43050000;
    for (motionIndex = 0; motionIndex < 0x1D; motionIndex++) {
        src = &D_0064D6B0[motionIndex * (s32)sizeof(CmpSystemLayoutRow)];
        p = work + motionIndex * (s32)sizeof(MenuSlotAnimation);
        ((RadarMenuWork *)p)->panels[0].currentX.f = ((CmpSystemLayoutRow *)src)->x;
        ((RadarMenuWork *)p)->panels[0].currentY.f = ((CmpSystemLayoutRow *)src)->y;
        ((RadarMenuWork *)p)->panels[0].currentAlpha = ((CmpSystemLayoutRow *)src)->alpha;
    }
    for (tabIndex = 0; tabIndex <= 0; tabIndex++) {
        p = work + (s32)(s64)tabIndex * (s32)sizeof(MenuSlotAnimation);
        ((RadarMenuWork *)p)->slide.currentX.s = 0;
        ((RadarMenuWork *)p)->slide.startX.s = 0;
        ((RadarMenuWork *)p)->slide.targetY.s = 0;
        ((RadarMenuWork *)p)->slide.startY.s = 0;
        ((RadarMenuWork *)p)->slide.targetAlpha = 0;
        ((RadarMenuWork *)p)->slide.startAlpha.u = 0;
        ((RadarMenuWork *)p)->slide.startFrame.s = 0;
        ((RadarMenuWork *)p)->slide.endFrame.s = 3;
    }
    itemResource = resourceFindByName((char *)D_005E5830);
    if (itemResource == NULL) {
        kAssertFail(D_0064E270, 0x15B);
    }
    menuResource = resourceFindByName((char *)D_005E5850);
    if (menuResource == NULL) {
        kAssertFail(D_0064E270, 0x15D);
    }
    ((RadarMenuWork *)work)->footerResource = (s32)(footerResource = resourceFindByName((char *)D_005E57F0));
    if (footerResource == NULL) {
        kAssertFail(D_0064E270, 0x15F);
    }
    extraResource = resourceFindByName((char *)D_005E5810);
    if (extraResource == NULL) {
        kAssertFail(D_0064E270, 0x161);
    }
    for (spriteIndex = 0; spriteIndex < 0x2A; spriteIndex++) {
        if (spriteIndex < 0x25) {
            slot = &((RadarMenuWork *)work)->sprites[spriteIndex].handle;
            spriteId = D_0064E240[spriteIndex];
            *slot = (s32)sdkSpriteNewNode((u32)menuResource, (u32)spriteId);
        } else if (spriteIndex < 0x28) {
            slot = &((RadarMenuWork *)work)->sprites[spriteIndex].handle;
            spriteId = D_0064E240[spriteIndex];
            *slot = (s32)sdkSpriteNewNode((u32)itemResource, (u32)spriteId);
        } else if (spriteIndex < 0x29) {
            slot = &((RadarMenuWork *)work)->sprites[spriteIndex].handle;
            spriteId = D_0064E240[spriteIndex];
            *slot = (s32)sdkSpriteNewNode((u32)footerResource, (u32)spriteId);
        } else {
            slot = &((RadarMenuWork *)work)->sprites[spriteIndex].handle;
            spriteId = D_0064E240[spriteIndex];
            *slot = (s32)sdkSpriteNewNode((u32)extraResource, (u32)spriteId);
        }
        if (*slot == 0) {
            kAssertFail(D_0064E270, 0x171);
        }
    }
    ((RadarMenuWork *)work)->messageSlot = nmMesWindowAcquire(&D_0064A790[0]);
    for (barIndex = 0; barIndex < 0xB; barIndex++) {
        p = work + (s32)(s64)barIndex * (s32)sizeof(RadarBarTarget);
        ((RadarMenuWork *)p)->bars[0].target = 1;
        ((RadarMenuWork *)p)->bars[0].current = 1;
    }
    ((RadarMenuWork *)work)->topWaveFrame = 0;
    ((RadarMenuWork *)work)->bottomWaveFrame = 0;
    ((RadarMenuWork *)work)->rowCount = datCommunityDefaultSetting();
    cmpSystemSetMode(work, 0);
}
/* measured: restores the unit setting after func_0035f5b0. */
#pragma opt_loop_invariants off

/* Save the previous selection before changing one of the three cursor slots. */
// FUN_0035FA00
s32 cmpSystemSetSelection(s32 work, s32 mode, s16 selection)
{
    u8 *selectionBase;
    s32 selectionOffset;

    selectionOffset = mode * 2;
    selectionBase = (u8 *)(selectionOffset + work);
    ((RadarMenuWork *)selectionBase)->previousSelection[0] = ((RadarMenuWork *)selectionBase)->selection[0];
    ((RadarMenuWork *)selectionBase)->selection[0] = selection;
    return 1;
}

/* Snapshot all current row positions and load the chosen system-menu transition table. */
// FUN_0035FA20
s32 cmpSystemSetMode(u8 *work, u32 mode)
{
    RadarMenuWork *menu = (RadarMenuWork *)work;
    u8 *layoutTable;
    s32 rowIndex;
    s32 targetIndex;
    u8 *rowBase;
    u8 *layoutRow;

    layoutTable = NULL;
    if (menu->mode.u == mode) {
        return 0;
    }
    for (rowIndex = 0; rowIndex < 0x1D; rowIndex++) {
        rowBase = work + rowIndex * (s32)sizeof(MenuSlotAnimation);
        ((RadarMenuWork *)(rowBase))->panels[0].startX.f = ((RadarMenuWork *)(rowBase))->panels[0].currentX.f;
        ((RadarMenuWork *)(rowBase))->panels[0].startY.f = ((RadarMenuWork *)(rowBase))->panels[0].currentY.f;
        ((RadarMenuWork *)(rowBase))->panels[0].startAlpha.u = ((RadarMenuWork *)(rowBase))->panels[0].currentAlpha;
    }
    switch (mode) {
    case 0:
        layoutTable = &D_0064D460[0];
        menu->drawFlags = 3;
        menu->footerMode = 0;
        break;
    case 1:
        layoutTable = &D_0064D6B0[0];
        menu->drawFlags = 3;
        menu->footerMode = 0;
        break;
    case 2:
        layoutTable = &D_0064D900[0];
        menu->drawFlags = 3;
        menu->footerMode = 0;
        break;
    case 3:
        layoutTable = &D_0064DB50[0];
        menu->drawFlags = 0xC;
        menu->footerMode = 0xF;
        memset(work + MEMBER_OFFSET(RadarMenuWork, bars), 0, sizeof(((RadarMenuWork *)0)->bars));
        break;
    case 4:
        layoutTable = &D_0064DDA0[0];
        menu->drawFlags = 0xC;
        menu->footerMode = 0xF;
        break;
    case 5:
        layoutTable = &D_0064DFF0[0];
        menu->drawFlags = 0xC;
        menu->footerMode = 0xF;
        break;
    default:
        kAssertFail(D_0064E270, 0x1CF);
        break;
    }
    if (layoutTable != NULL) {
        for (targetIndex = 0; targetIndex < 0x1D; targetIndex++) {
            layoutRow = layoutTable + targetIndex * (s32)sizeof(CmpSystemLayoutRow);
            rowBase = work + targetIndex * (s32)sizeof(MenuSlotAnimation);
            ((RadarMenuWork *)(rowBase))->panels[0].targetX.f = ((CmpSystemLayoutRow *)(layoutRow))->x;
            ((RadarMenuWork *)(rowBase))->panels[0].targetY.f = ((CmpSystemLayoutRow *)(layoutRow))->y;
            ((RadarMenuWork *)(rowBase))->panels[0].targetAlpha = ((CmpSystemLayoutRow *)(layoutRow))->alpha;
            ((RadarMenuWork *)(rowBase))->panels[0].startFrame.s = ((CmpSystemLayoutRow *)(layoutRow))->startFrame;
            ((RadarMenuWork *)(rowBase))->panels[0].endFrame.s = ((CmpSystemLayoutRow *)(layoutRow))->endFrame;
        }
        menu->mode.u = mode;
        menu->elapsed = 0;
    }
    return 1;
}
