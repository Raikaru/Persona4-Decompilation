#include "btl_formation_copy_default_internal.h"
#include "btl_formation_entry_alloc_internal.h"
#include "btl_formation_release_internal.h"
#include "mdl_effect_tree_destroy_api.h"
#include "model_lifetime_layer_api.h"
#include "btl_formation_attach_lifetime_internal.h"
#include "btl_effect_internal.h"
#include "btl_target_state_packet_internal.h"
#include "include_asm.h"
#include "type.h"

/* Canonical grouped function declarations. */
extern u8* DAT_0076449c;
extern void* (*jtbl_008873E8[])(u32 size, u32 align);
extern char D_00609558[];



/* Rebuild dirty visible placements from the selected formation slot, then apply visibility flags
 * and packed color. */
// FUN_001D7140
void btlEffectRefreshPlacementState(u8* placement)
{
    BtlEffectNode *nodeState;
    BtlEffectPlacement *placementState = (BtlEffectPlacement *)(placement);
    s16 slotIndex;
    s32 formationOrState;
    s32 effect;
    s32 model;
    s32 oldFormation;
    s32 unit;
    u8* node;
    u8* visibleNode;
    s32 formation;
    u8* hiddenNode;
    s32 slotOffset;

    if ((((BtlBattleState *)((u8*)DAT_0076449c))->flags & 0x40000) != 0)
    {
        if ((*placement & 1) != 0)
        {
            node = *(u8* *)&((BtlEffectPlacement *)(placement))->node;
            nodeState = (BtlEffectNode *)(node);
            formationOrState = *(s32 *)&((BtlEffectNode *)(node))->formation;
            if (formationOrState != 0)
            {
                btlFormationResetState((BtlAttachWork *)formationOrState);
                *(s32 *)&nodeState->formation = 0;
            }
            effect = *(s32 *)&((BtlEffectNode *)(node))->effect;
            if (effect != 0)
            {
                mdlEffectDestroyWithNodes((u8 *)((u32)effect));
                *(s32 *)&nodeState->effect = 0;
            }
            model = *(s32 *)&((BtlEffectNode *)(node))->model;
            if (model != 0)
            {
                mdlDestroyModelObject((u8 *)((u32)model));
                *(s32 *)&nodeState->model = 0;
            }
            *(s32 *)&((BtlEffectNode *)(node))->color = -1;
            *(s8 *)&((BtlEffectNode *)(node))->fadeStep = 0x14;
            *(s32 *)&((BtlEffectNode *)(node))->counter = 0;
            ((BtlEffectNode *)(node))->flags = 0x200;
            oldFormation = *(s32 *)&((BtlEffectPlacement *)(placement))->formation;
            if (oldFormation != 0)
            {
                btlFormationSetPlacement((struct BtlFormationState *)((u32)oldFormation));
                *(s32 *)&placementState->formation = 0;
            }
            slotIndex = ((BtlEffectPlacement *)(placement))->slotIndex;
            if (slotIndex != -1)
            {
                formationOrState = (s32)DAT_0076449c;
                slotOffset = slotIndex * 4;
                formation = *(s32 *)&((BtlBattleState *)((u8 *)(slotOffset + formationOrState)))->formations[0];
                *(s32 *)&placementState->formation = formation;
                btlFormationCopyDefault((s32)((u8*)formation));
                unit = ((BtlEffectPlacement *)(placement))->unit;
                *(s32 *)&((BtlEffectNode *)(*(u8* *)&placementState->node))->formation =
                    (s32)(u8 *)(btlFormationAllocEntry((struct BtlFormationState *)(placementState->formation), 1, (struct BtlUnit *)(unit), (struct BtlUnit *)(unit), 0));
            }
            *placement &= (u8)~1;
        }
        if (((BtlEffectPlacement *)(placement))->slotIndex != -1)
        {
            visibleNode = *(u8* *)&((BtlEffectPlacement *)(placement))->node;
            *(u16*)visibleNode |= 0x30;
            *(s32 *)&((BtlEffectNode *)(*(u8* *)&((BtlEffectPlacement *)(placement))->node))->color = *(s32 *)&((BtlEffectPlacement *)(placement))->color;
            return;
        }
        hiddenNode = *(u8* *)&((BtlEffectPlacement *)(placement))->node;
        *(u16*)hiddenNode &= (u16)~0x30;
    }
}

