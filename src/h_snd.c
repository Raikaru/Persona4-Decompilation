#include "h_snd_internal.h"
#include "type.h"
#include "sdk_snd_internal.h"
#include "sdk_snd_slot_internal.h"

extern HsndSlotWork D_008D3ED0[HSND_SLOT_COUNT];
#define sSlotWork D_008D3ED0
extern u8 sSlotWork_alt[];

/* Advances one deferred decoder request, either by file index or three memory buffers. */
// FUN_00459790
void hsndSlotUpdate(HsndSlotWork* slot)
{
    switch (slot->state)
    {
        case HSND_SLOT_INIT:
            slot->state = HSND_SLOT_STARTING;
            break;

        case HSND_SLOT_STARTING:
            break;

        case HSND_SLOT_REQUESTED:
            if (slot->fromMemory == 0)
            {
                sdkSndLoadDecodeFiles(slot->decoderSlot, slot->fileIndex);
            }
            else
            {
                sdkSndLoadDecodeBuffers(slot->decoderSlot, slot->fileIndex, slot->input, slot->inputSize,
                               slot->intermediate, slot->intermediateSize, slot->output, slot->outputSize);
            }
            slot->state = HSND_SLOT_LOADING;
            break;

        case HSND_SLOT_LOADING:
            if (sdkSndIsDecodeSlotReady(slot->decoderSlot) != 0)
            {
                slot->completed = 1;
                slot->state = HSND_SLOT_STARTING;
            }
            break;

        default:
            break;
    }
}


/* Queues sound id for playback through the sound manager; always reports success. */
// FUN_004599A0
u8 hsndQueueSound(s32 id, s32 unused)
{
    sdkSndPlayCue(id, 1);
    return 1;
}


/* Reports whether the slot is in the starting state (HSND_SLOT_STARTING). */
// FUN_0045A890
u32 hsndSlotIsStarting(s32 slotIndex)
{
    s16 index;

    index = slotIndex;
    return sSlotWork[index].state == HSND_SLOT_STARTING;
}
extern void (*D_00887300[])();
extern s32 (*D_00887310[])(s32, void *, s32);
extern void (*D_00887304[])();
extern void (*D_008873EC[])(void *);
extern void (*D_008873FC[])(s32 param, u8* arg);
extern s32 D_008D2F2C[];
extern s16 D_008D2F34[];
/* Return channel three's requested track identifier, or minus one when its request is inactive. */
// FUN_0045B400
s32 hsndGetCurrentTrack(void)
{
    if (D_008D2F2C[0] == 0) {
        return -1;
    }
    return D_008D2F34[0];
}


