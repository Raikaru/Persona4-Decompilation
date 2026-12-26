#ifndef DAT_PAD_SEQUENCE_API_H
#define DAT_PAD_SEQUENCE_API_H
#include "type.h"
/* Both the gate and the pad owner forward the four halfword sequence parameters. */
void datEntryDrawGatedByFlag39(s16 duration, s16 buttons, s16 onFrames, s16 offFrames);
void sdkPadStartSequence(s16 duration, s16 buttons, s16 onFrames, s16 offFrames);
#endif
