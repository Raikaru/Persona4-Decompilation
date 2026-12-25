#include "sequence_request_internal.h"
#include "btl_action_internal.h"
#include "Kosaka/k_command_internal.h"
#include "include_asm.h"
#include "type.h"
#include "dat_saved_party_money_internal.h"
#include "scr_internal.h"
#include "effect_instance_internal.h"

extern s32 D_006367C0[];
extern s16 D_00636A40[];
extern char D_00635C00[];
extern char D_00635C20[];
extern char D_00635C40[];
extern char D_00635C60[];
extern u32 datGetMoney(void);
extern s32 iGpffffb480;


extern u8 D_00635BF0[];
extern u8 D_007963D0[];
extern u16 D_008C024E[];
extern f32 fGpffff8200;



// Common script command ADD_PC_MONEY (p4flow Common 0x0050): adds money, clamped between zero and
// 9,999,999.
// FUN_0025D000
s32 scrCommonAddPcMoney(void) {
    s32 currentMoney;
    s32 newMoney;
    currentMoney = datGetMoney();

    newMoney = currentMoney + scrGetParamInt(0);
    if (newMoney <= 0x0098967F) {
        goto block_1;
    }
    newMoney = 0x0098967FU;
block_1:
    if (newMoney < 0) {
        newMoney = 0;
    }
    datSetMoney((u32)newMoney);
    scrSetReturnInt(datGetMoney());
    return 1;
}

// Common script command CALL_NAME_ENTRY (p4flow Common 0x0051): opens the name entry screen (mode
// 0x1C).
// FUN_0025D090
s32 scrCommonCallNameEntry(void) {
    if (scrGetCmdTimer() == 0) {
        sequenceRequest(0x1C, 0, 0, 0);
        goto block_4;
    }
    if (timeLimitTaskExists() == 0) {
        return 1;
    }
block_4:
    return 0;
}

