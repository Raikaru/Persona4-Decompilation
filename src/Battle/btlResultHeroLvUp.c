#include "sdk_sprite_lookup_internal.h"
#include "kwln_task_query_internal.h"
#include "sdk_ot_append_api.h"
#include "runtime_debug_site_internal.h"
#include "g_data_internal.h"
#include "include_asm.h"
/* Original translation unit btlResultHeroLvUp.c (from __FILE__ assert strings). */
#include "type.h"
#include "nm_message_window_api_internal.h"
#include "sdk_snd_internal.h"
#include "btl_result_ui_internal.h"
#include "member_access.h"

/* btlLogoTitleCreate allocates this same work; its draw and unlock callbacks
 * consume the other views of the fields used by the hero update. */
typedef char BtlLogoQueueNextOffset[MEMBER_OFFSET(BtlLogoWork, queueNext) == 0x0C ? 1 : -1];
typedef char BtlLogoQueueTailOffset[MEMBER_OFFSET(BtlLogoWork, queueTail) == 0x10 ? 1 : -1];
typedef char BtlLogoParentOffset[MEMBER_OFFSET(BtlLogoWork, parentWork) == 0x3C ? 1 : -1];
typedef char BtlLogoMessagePhaseOffset[MEMBER_OFFSET(BtlLogoWork, messagePhase) == 0x40 ? 1 : -1];
typedef char BtlLogoStageOffset[MEMBER_OFFSET(BtlLogoWork, signedStage) == 0x44 ? 1 : -1];
typedef char BtlLogoWipeOffset[MEMBER_OFFSET(BtlLogoWork, wipeHandle) == 0x4C ? 1 : -1];
typedef char BtlLogoSpritesOffset[MEMBER_OFFSET(BtlLogoWork, spriteBanks) == 0x50 ? 1 : -1];
typedef char BtlLogoPersonaOffset[MEMBER_OFFSET(BtlLogoWork, personaState) == 0x58 ? 1 : -1];
typedef char BtlLogoPersonaSize[sizeof(SflPersonaState) == 0x1C ? 1 : -1];

s16 datGetPartyId(s32 idx);
u32 datCalcIsDeadById(s16 unitId);
void btlSoundPlayIndexed(u16 voiceIndex);
void btlSoundStopBank3(void);
void btlVoicePlayIdCue(u16 context, s32 value);
void btlVoiceFadeOut(void);
extern u32 datCalcRandomBelow(u32 limit);

extern char D_00629660[];
s32 btlLogoUnlockStage(u8* work);
extern u8 nmMesWindowOpenCurrent(u8 *message);
void nmMesWindowSetCurrentString(s32 variable, void* text);
s32 datMemberNoticeTryBegin(s32 stepMode);
void sprintf(void* dst, void* fmt, s32 value);
u8* H_Cdvd_GetArchiveEntry(u8* request, s32 entryIndex, s32* size);
s32 datCalcGetLevelById(s32 unitId);
extern u16 D_008C024C[];
extern u16 D_008C024E[];
extern char iGpffffa5C8;
void sflDataResetPersonaState(void* state);
void sflDataLoadPersonaState(void* work, s16 pcId);
s32 datScreenWipeTaskCreate(u8* parentAddress, s32 textureId);
void radarDrawEdge(s32 work, s32 value, s32 context, s32 option);
void datScreenWipeSetColor(s32 task, s32 color);
s32 btlShuffleOverlayIdle(void);

extern u32 D_00795F20[];
extern u32 iGpffffa5C0[2];

/* Choose a living party member for a level-up voice cue, or use the protagonist fallback cue group. */
// FUN_00221AB0
void btlResultHeroLvUpInit(void)
{
    s16 list[4];
    s32 i = 0;
    s32 count = 0;
    s32 val;

    for (; i < 4; i++) {
        s16 v = datGetPartyId(i);

        if (v != 0 && datCalcIsDeadById(v) == 0) {
            list[count++] = v;
        }
    }
    if (count > 0 && datCalcRandomBelow(0x64) < 0x32) {
        s16 pick = list[datCalcRandomBelow(count)];

        switch (pick) {
        case 2:
            val = 0xE2;
            break;
        case 3:
            val = 0x16C;
            break;
        case 4:
            val = 0x1F3;
            break;
        case 6:
            val = 0x27A;
            break;
        case 7:
            val = 0x301;
            break;
        case 8:
            val = 0x387;
            break;
        default:
        case 0:
        case 1:
        case 5:
            kAssertFail(D_00629660, 0x98);
            val = 0;
            break;
        }
        {
            s16 sound = (s16)(val + 0x80 + datCalcRandomBelow(3));

            btlVoiceFadeOut();
            btlSoundPlayIndexed((u16)sound);
        }
        return;
    }
    {
        s16 v = (datGetFlag(0x38) != 0) ? 5 : 8;

        switch (v) {
        case 5:
            val = 0x1D7;
            break;
        case 8:
            val = 0x192;
            break;
        default:
            kAssertFail(D_00629660, 0xAA);
            val = 0;
            break;
        }
    }
    {
        s16 sound = (s16)(val + datCalcRandomBelow(3));

        btlSoundStopBank3();
        btlVoicePlayIdCue((u16)sound, 3);
    }
}

/* Sequence the hero level and unlock messages, then delay before completion. The archive handle is
 * read from the shared result parent. */
// FUN_00221CF0
#pragma tailcall off
s32 btlResultHeroLvUpStep(BtlLogoWork* work)
{
    BtlLogoWork* result = work;
    u32 levelText[4];
    u32 unlockText[4];

    switch (result->messagePhase) {
    case 0:
        if ((work->flags & 8) || (D_008C024E[0] & 0x50) ||
            ((D_008C024C[0] & 0x10) && ((work->frame = result->frame + 1) > 4))) {
            nmMesWindowOpenCurrent((u8 *)((s32)H_Cdvd_GetArchiveEntry(*(u8 **)&((BtlResultWork *)result->parentWork)->file, 0, 0)));
            sprintf(levelText, &iGpffffa5C8, datCalcGetLevelById(1) & 0xFF);
            nmMesWindowSetCurrentString(0, levelText);
            nmMesWindowShowCurrentRecord(3);
            work->messagePhase = 1;
        }
        break;
    case 1:
        if (datMemberNoticeTryBegin(1) == 0) {
            if (btlLogoUnlockStage((u8*)result) != 0) {
                nmMesWindowShowCurrentRecord(4);
                result->messagePhase = 2;
            } else {
                work->messagePhase = 4;
            }
        }
        break;
    case 2:
        if (datMemberNoticeTryBegin(1) == 0) {
            sdkSndStartStream(1, 0, 3, 0);
            sprintf(unlockText, &iGpffffa5C8, work->signedStage);
            nmMesWindowSetCurrentString(0, unlockText);
            nmMesWindowShowCurrentRecord(5);
            work->messagePhase = 3;
        }
        break;
    case 3:
        if (datMemberNoticeTryBegin(1) == 0) {
            work->messagePhase = 4;
        }
        break;
    case 4:
        nmMesWindowResetCurrent();
        result->frame = 0;
        work->messagePhase = 5;
        /* fallthrough */
    case 5:
        if ((work->frame = 1 + result->frame) <= 4) {
            break;
        }
        return 1;
    default:
        kAssertFail(D_00629660, 0x12D);
        break;
    }
    return 0;
}
#pragma tailcall on

/* Drive the hero result task, wipe, persona descriptor and message lifecycle until teardown. Parent
 * archive/flags and the two sprite names retain their established external storage. */
// FUN_00221F40
s32 btlResultHeroLvUpRun(u8* task)
{
    BtlLogoWork* work = (BtlLogoWork*)kwlnTaskGetWork((void *)(u32)task);
    s32 i;

    work->queueNext = 0;
    work->queueTail = 0;
    PrimAppendNode(D_00795F20, &work->queueNext);
    switch (work->stateBits) {
    case 0:
        sflDataResetPersonaState(&work->personaState);
        sflDataLoadPersonaState(&work->personaState, 1);
        work->wipeHandle = datScreenWipeTaskCreate(task, 1);
        radarDrawEdge(work->wipeHandle, 2, 1, 0);
        datScreenWipeSetColor(work->wipeHandle, 0);
        work->flags |= 2;
        work->stateBits = 1;
        /* fallthrough */
    case 1:
        for (i = 0; i < 2; i++) {
            s32* slot = &work->spriteBanks[i];

            *slot = (s32)resourceFindByName((char *)iGpffffa5C0[i]);
            if (*slot == 0) {
                kAssertFail(D_00629660, 0x52);
            }
        }
        btlResultHeroLvUpInit();
        work->stateBits = 2;
        break;
    case 2:
        if (btlResultHeroLvUpStep(work) != 0) {
            s32 f = *(s32 *)&((BtlResultWork *)work->parentWork)->awards.flags;

            if (f & 8) {
                work->stateBits = 3;
                nmMesWindowOpenCurrent((u8 *)((s32)H_Cdvd_GetArchiveEntry(*(u8 **)&((BtlResultWork *)work->parentWork)->file, 0, 0)));
                nmMesWindowShowCurrentRecord(1);
            } else if (f & 0x10) {
                work->flags &= 0xFFFE;
                work->stateBits = 6;
            } else {
                work->flags &= 0xFFFE;
                work->stateBits = 6;
                work->flags |= 4;
            }
        }
        break;
    case 3:
        if (datMemberNoticeTryBegin(1) == 0) {
            nmMesWindowResetCurrent();
            work->flags &= 0xFFFE;
            work->stateBits = 6;
        }
        break;
    case 4:
        if (btlShuffleOverlayIdle() != 0) {
            work->stateBits = 5;
        case 5:
            if ((work->flags & 4) || (++work->frame >= 5)) {
                work->flags &= 0xFFFD;
                radarDrawEdge(work->wipeHandle, 2, 0, 1);
                return -1;
            }
            break;
        }
        break;
    case 6:
        break;
    default:
        break;
    }
    return 0;
}
