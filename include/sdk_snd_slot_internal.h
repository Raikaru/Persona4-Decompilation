#ifndef SDK_SND_SLOT_INTERNAL_H
#define SDK_SND_SLOT_INTERNAL_H

#include "type.h"

/* Six deferred decoder requests shared by sdkSndQueueSlotRequest,
 * sdkSndSetSlotTrack, sdkSndUpdate and hsndSlotUpdate. File requests
 * select a file index; memory requests carry three buffers and sizes. */
#define HSND_SLOT_COUNT 6
enum HsndSlotState {
    HSND_SLOT_INIT = 0,
    HSND_SLOT_STARTING = 1,
    HSND_SLOT_REQUESTED = 2,
    HSND_SLOT_LOADING = 3
};

typedef struct HsndSlotWork {
    s16 state;
    s16 fileIndex;
    s16 decoderSlot;
    s16 pad6;
    u32 completed;
    s16 fromMemory;
    s16 padE;
    void *input;
    void *intermediate;
    void *output;
    u32 inputSize;
    u32 intermediateSize;
    u32 outputSize;
} HsndSlotWork;

void hsndSlotUpdate(HsndSlotWork *slot);
u32 hsndSlotIsStarting(s32 slotIndex);
void sdkSndLoadDecodeFiles(s16 index, s16 fileIndex);
u32 sdkSndIsDecodeSlotReady(s16 index);
s32 sdkSndSetSlotTrack(s32 slotIndex, s16 trackId);

#endif
