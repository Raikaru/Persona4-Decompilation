#include "dat_calc_hp_internal.h"
#include "dat_calc_get_armor_property_internal.h"
#include "dat_calc_enemy_table_flag_internal.h"
#include "dat_calc_level_internal.h"
#include "dat_calc_skill_element_internal.h"
#include "runtime_debug_site_internal.h"
#include "include_asm.h"
#include "type.h"
#include "datScript_internal.h"
#include "datPersona_internal.h"

extern char D_00635980[];          /* "datScript.c" assert file name */


#define K_ASSERT(condition, line) \
    if (!(condition)) { kAssertFail(D_00635980, (line)); }

#include "dat_skill_entry_internal.h"
#include "btl_effect_internal.h"
extern u16* D_00881460[];   /* current command target unit 1 */
extern u16* D_00881464[];   /* current command target unit 2 */
extern s32 D_00881468[];    /* last calculation result */
extern u16 D_0088146C[];    /* current command id */
extern s32 D_00881470[];    /* current command parameter */
extern u16 D_00881474[];    /* command flags (bit0 = has result) */

extern u8* DAT_0076449c;    /* battle global work base */
extern u8* DAT_007644A8;    /* command data table (0x28-byte entries) */
extern u8* DAT_007644E4;    /* level-difference float table */
extern u8* DAT_007644E8;    /* level-difference float table (0x18 offset) */
extern u8* DAT_007644F0;    /* parameter table (s16 entries) */
extern u8* DAT_007644F4;    /* parameter table (s16 entries) */

s32 datCalcMaxHp(u16* unit);
s32 datCalcGetBattleStat(u16* unit, u32 statIndex);
s32 datCalcGetAffinity(u8* unit, s32 elementIndex);
s32 datCalcStatusElement(s16 skillId, s32 statusMask);
s32 datCalcGetWeaponProperty(u16* unitWords, s32 propertyKind);
/* Install source, target and skill context, dispatch the integer formula, and require it to publish a result. */
// FUN_00244F60

s32 datScriptRunCalc(u32 calculationKind, u16* sourceUnit, u16* targetUnit, u16 commandId, s32 parameter)
{
    D_0088146C[0] = commandId;
    D_00881460[0] = sourceUnit;
    D_00881464[0] = targetUnit;
    D_00881470[0] = parameter;
    D_00881474[0] &= 0xFFFE;
    K_ASSERT(calculationKind < 0xB, 0x7A);
    ((void (*)())D_00635950[calculationKind])();
    K_ASSERT(D_00881474[0] & 1, 0x82);
    return D_00881468[0];
}

/* Evaluate a floating-point formula term, such as level, HP, SP or affinity, for the current
 * attacker or target in the command context. Assert on unsupported terms. */
// FUN_00245030

/* Skill bytes 0x12 and 0x16 follow DatSkillEntry; the battle-global fields at 0xC58 and 0xC5E have
 * no known owning layout. */
f32 datScriptCalcFloat(u32 term, s32 parameter)
{
    f32 result;
    f32 value;
    u16 *unit;
    u8 *command;
    s32 affinityPercent;
    s16 diff;
    s16 element;
    s16 step;
    s16 tier;
    s16 sourceLevel;
    s16 targetLevel;

    switch (term) {
    case 1:
        K_ASSERT(D_00881460[0] != 0, 0xA5);
        result = (f32)(u32)datCalcGetLevel((struct DatUnit *)(D_00881460[0]));
        break;
    case 2:
        K_ASSERT(D_00881464[0] != 0, 0xA9);
        result = (f32)(u32)datCalcGetLevel((struct DatUnit *)(D_00881464[0]));
        break;
    case 3:
        K_ASSERT(D_00881460[0] != 0, 0xAD);
        result = (f32)(u32)(s32)(datCalcGetHp((struct DatUnit *)(D_00881460[0])));
        break;
    case 4:
        K_ASSERT(D_00881464[0] != 0, 0xB1);
        result = (f32)(u32)(s32)(datCalcGetHp((struct DatUnit *)(D_00881464[0])));
        break;
    case 5:
        K_ASSERT(D_00881460[0] != 0, 0xB5);
        result = (f32)(u32)datCalcMaxHp(D_00881460[0]);
        break;
    case 6:
        K_ASSERT(D_00881464[0] != 0, 0xB9);
        result = (f32)(u32)datCalcMaxHp(D_00881464[0]);
        break;
    case 7:
        K_ASSERT(D_00881460[0] != 0, 0xBD);
        result = (f32)(u32)D_00881460[0][5];
        break;
    case 8:
        K_ASSERT(D_00881464[0] != 0, 0xC1);
        result = (f32)(u32)D_00881464[0][5];
        break;
    case 9:
        K_ASSERT(D_00881460[0] != 0, 0xC5);
        result = (f32)(u32)datCalcMaxSp(D_00881460[0]);
        break;
    case 10:
        K_ASSERT(D_00881464[0] != 0, 0xC9);
        result = (f32)(u32)datCalcMaxSp(D_00881464[0]);
        break;
    case 11:
        K_ASSERT(D_00881460[0] != 0, 0xCD);
        result = (f32)(u32)(datCalcGetAffinity((u8 *)D_00881460[0],
                     (s16)datCalcSkillElement((struct DatUnit *)((u8 *)D_00881460[0]), D_0088146C[0])) & 0xFFFF) / 100.0f;
        break;
    case 12:
        K_ASSERT(D_00881460[0] != 0, 0xD3);
        K_ASSERT(D_00881464[0] != 0, 0xD4);
        result = (f32)(u32)(datCalcGetAffinity((u8 *)D_00881464[0],
                     (s16)datCalcSkillElement((struct DatUnit *)((u8 *)D_00881460[0]), D_0088146C[0])) & 0xFFFF) / 100.0f;
        break;
    case 15:
    case 16:
        if (term == 0xF) {
            unit = D_00881460[0];
        } else {
            unit = D_00881464[0];
        }
        element = (s16)datCalcStatusElement((s16)D_0088146C[0], D_00881470[0]);
        K_ASSERT(element < 0x13, 0xE3);
        switch (element) {
        case -1:
        case 0x10:
        case 0x11:
            affinityPercent = 0x64;
            break;
        default:
            affinityPercent = datCalcGetAffinity((u8 *)unit, element);
            break;
        }
        result = (f32)(u32)(affinityPercent & 0xFFFF) / 100.0f;
        break;
    case 13:
        K_ASSERT(parameter < 5, 0xF7);
        K_ASSERT(D_00881460[0] != 0, 0xF8);
        result = (f32)(u32)datCalcGetBattleStat(D_00881460[0], parameter & 0xFFFF);
        break;
    case 14:
        K_ASSERT(parameter < 5, 0x101);
        K_ASSERT(D_00881464[0] != 0, 0x102);
        result = (f32)(u32)datCalcGetBattleStat(D_00881464[0], parameter & 0xFFFF);
        break;
    case 17:
        K_ASSERT((s32)D_0088146C[0] < 0x1B8, 0x106);
        command = &DAT_007644A8[D_0088146C[0] * 0x28];
        if (command[0] & 2) {
            K_ASSERT(D_00881460[0] != 0, 0x109);
            result = (f32)(u32)datCalcGetWeaponProperty(D_00881460[0], 1);
        } else {
            result = (f32)(u32)command[0xE];
        }
        break;
    case 18:
        K_ASSERT((s32)D_0088146C[0] < 0x1B8, 0x110);
        result = (f32)(u32)DAT_007644A8[D_0088146C[0] * 0x28 + 0x19];
        break;
    case 19:
        K_ASSERT((s32)D_0088146C[0] < 0x1B8, 0x114);
        command = &DAT_007644A8[D_0088146C[0] * 0x28];
        if ((command[0] & 2) || (command[0x11] == 0x10)) {
            K_ASSERT(D_00881460[0] != 0, 0x118);
            result = (f32)(u32)datCalcGetWeaponProperty(D_00881460[0], 0);
        } else if (D_00881470[0] == 1) {
            result = (f32)((DatSkillEntry *)command)->power;
        } else if (D_00881470[0] == 2) {
            result = (f32)((DatSkillEntry *)command)->spPower;
        } else {
            kAssertFail(D_00635980, 0x123);
        }
        break;
    case 20:
        K_ASSERT((s32)D_0088146C[0] < 0x1B8, 0x128);
        command = &DAT_007644A8[D_0088146C[0] * 0x28];
        if (command[0] & 2) {
            K_ASSERT(D_00881460[0] != 0, 0x12B);
            result = (f32)(u32)datCalcGetWeaponProperty(D_00881460[0], 2);
        } else {
            result = (f32)(u32)command[0x25];
        }
        break;
    case 21:
        K_ASSERT((s32)D_0088146C[0] < 0x1B8, 0x132);
        result = 100.0f;
        break;
    case 22:
        result = 31000.0f;
        break;
    case 23:
        K_ASSERT(D_00881460[0] != 0, 0x139);
        K_ASSERT(D_00881464[0] != 0, 0x13A);
        sourceLevel = (s16)(datCalcGetLevel((struct DatUnit *)(D_00881460[0])) & 0xFF);
        targetLevel = (s16)(datCalcGetLevel((struct DatUnit *)(D_00881464[0])) & 0xFF);
        diff = (s16)(sourceLevel - targetLevel);
        if (diff < -0x1F) {
            diff = -0x1F;
        } else if (diff > 0x1F) {
            diff = 0x1F;
        }
        if ((datCalcEnemyHasTableFlag((struct DatUnit *)(D_00881460[0])) == 0) && (datCalcEnemyHasTableFlag((struct DatUnit *)(D_00881464[0])) == 0)) {
            result = ((f32 *)DAT_007644E4)[(s16)(diff + 0x1F)];
        } else {
            result = ((f32 *)DAT_007644E4)[(s16)(diff + 0x5E)];
        }
        break;
    case 24:
        K_ASSERT(D_00881460[0] != 0, 0x160);
        K_ASSERT(D_00881464[0] != 0, 0x161);
        sourceLevel = (s16)(datCalcGetLevel((struct DatUnit *)(D_00881460[0])) & 0xFF);
        targetLevel = (s16)(datCalcGetLevel((struct DatUnit *)(D_00881464[0])) & 0xFF);
        if (targetLevel < sourceLevel) {
            step = (s16)((sourceLevel - targetLevel) - 1);
        } else {
            step = (s16)((sourceLevel - targetLevel) + 1);
        }
        step /= 3;
        if (step < -6) {
            step = -6;
        } else if (step > 6) {
            step = 6;
        }
        result = ((f32 *)(DAT_007644E8 + 0x18))[step];
        break;
    case 25:
        K_ASSERT(D_00881460[0] != 0, 0x173);
        tier = (s16)((s16)(datCalcGetBattleStat(D_00881460[0], PERSONA_STAT_MAG) & 0xFF) / 10);
        if (tier > 9) {
            tier = 9;
        }
        result = (f32)((s16 *)DAT_007644F0)[tier];
        break;
    case 26:
        K_ASSERT(D_00881460[0] != 0, 0x17B);
        tier = (s16)((s16)(datCalcGetBattleStat(D_00881460[0], PERSONA_STAT_MAG) & 0xFF) / 5);
        if (tier > 0x14) {
            tier = 0x14;
        }
        result = (f32)((s16 *)DAT_007644F4)[tier];
        break;
    case 27:
        result = (f32)(((BtlBattleState *)DAT_0076449c)->partyActionCount + 1);
        break;
    case 28:
        result = (f32)D_00881468[0];
        break;
    case 29:
        K_ASSERT(D_00881460[0] != 0, 0x189);
        result = (f32)(u32)datCalcGetArmorProperty((struct DatUnit *)(D_00881460[0]), 0);
        break;
    case 30:
        K_ASSERT(D_00881460[0] != 0, 0x18D);
        result = (f32)(u32)datCalcGetArmorProperty((struct DatUnit *)(D_00881460[0]), 1);
        break;
    case 31:
        K_ASSERT(D_00881464[0] != 0, 0x191);
        result = (f32)(u32)datCalcGetArmorProperty((struct DatUnit *)(D_00881464[0]), 0);
        break;
    case 32:
        K_ASSERT(D_00881464[0] != 0, 0x195);
        result = (f32)(u32)datCalcGetArmorProperty((struct DatUnit *)(D_00881464[0]), 1);
        break;
    case 33:
        K_ASSERT(D_00881460[0] != 0, 0x199);
        K_ASSERT(D_00881464[0] != 0, 0x19A);
        sourceLevel = (s16)(datCalcGetLevel((struct DatUnit *)(D_00881460[0])) & 0xFF);
        targetLevel = (s16)(datCalcGetLevel((struct DatUnit *)(D_00881464[0])) & 0xFF);
        diff = (s16)(sourceLevel - targetLevel);
        if (diff < -0x1F) {
            diff = -0x1F;
        } else if (diff > 0x1F) {
            diff = 0x1F;
        }
        if ((datCalcEnemyHasTableFlag((struct DatUnit *)(D_00881460[0])) == 0) && (datCalcEnemyHasTableFlag((struct DatUnit *)(D_00881464[0])) == 0)) {
            result = ((f32 *)DAT_007644E4)[(s16)(diff + 0x1F)];
        } else {
            result = ((f32 *)DAT_007644E4)[(s16)(diff + 0x5E)];
        }
        break;
    case 34:
        result = (f32)(u32)((BtlBattleState *)DAT_0076449c)->escapeCount;
        break;
    default:
        kAssertFail(D_00635980, 0x1C3);
        break;
    }
    return result;
}

/* measured: retail compiles this setter at optimization level 1. */
#pragma push
#pragma optimization_level 1
/* Store the script result value and set the flag marking that a result is available. */
// FUN_00246450
void datScriptSetResult(s32 value)
{
    D_00881474[0] |= 1;
    D_00881468[0] = value;
}
#pragma pop
/* Report whether the current source unit is not an enemy; a missing source asserts. */
// FUN_00246480

s32 datScriptTargetIsNotEnemy(void)
{
    K_ASSERT(D_00881460[0] != 0, 0x1FD);
    return !(*D_00881460[0] & 4);
}
/* Test whether the selected skill takes its properties from the source weapon; out-of-range IDs assert. */
// FUN_002464E0

s32 datScriptCmdFlag2Set(void)
{
    K_ASSERT(D_0088146C[0] < 0x1B8, 0x21A);
    return (DAT_007644A8[(u32)D_0088146C[0] * 0x28] & 2) != 0;
}
