#ifndef EFFECT_AFTER_INTERNAL_H
#define EFFECT_AFTER_INTERNAL_H

#include "type.h"

/* Relocated afterimage pack prefix; section tables follow this 0x24-byte header.
 * The owner word is shared with the model-effect pack creation/release paths. */
typedef struct RuntimeWork {
    s32 flags; /* +0x0 */
    union { s16 signedHalf; u16 half; } sectionCount; /* +0x4 */
    u16 parameterCount; /* +0x6 */
    u16 materialCount; /* +0x8 */
    u8 padA[0x2];
    u8 * sections; /* +0xC */
    u8 * parameters; /* +0x10 */
    u8 * materials; /* +0x14 */
    u8 * timing; /* +0x18 */
    union { s32* signedWords; u8 * bytes; u8 ** byteTable; } commands; /* +0x1C */
    s32 owner; /* +0x20: compared by AfPackReleaseByOwner */
} RuntimeWork;

#include "effect_after_queue_internal.h"

#endif
