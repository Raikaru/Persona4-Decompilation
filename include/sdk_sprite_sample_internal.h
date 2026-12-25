#ifndef SDK_SPRITE_SAMPLE_INTERNAL_H
#define SDK_SPRITE_SAMPLE_INTERNAL_H

#include "type.h"
#include "member_access.h"

/* sdkSpriteNewNode allocates 0x2C bytes. All sample writers use the same
 * byte record; retain the signed and raw-bit views which preserve EE transport. */
typedef struct SdkSpriteSample {
    u32 packAddress, recordIndex;
    f32 x, y;
    union { u8 alphaSubtract; s8 signedAlphaSubtract; };
    u8 fade;
    u8 pad12[2];
    s16 extendX, extendY;
    f32 angle;
    s16 pivotX, pivotY;
    union { u16 scaleX; s16 signedScaleX; };
    union { u16 scaleY; s16 signedScaleY; };
    union { f32 depth; s32 depthBits; };
    u8 red, green, blue, pad2B;
} SdkSpriteSample;

typedef char SdkSpriteSampleSizeCheck[sizeof(SdkSpriteSample) == 0x2C ? 1 : -1];
typedef char SdkSpriteSamplePositionCheck[MEMBER_OFFSET(SdkSpriteSample, x) == 0x08 ? 1 : -1];
typedef char SdkSpriteSampleAlphaCheck[MEMBER_OFFSET(SdkSpriteSample, alphaSubtract) == 0x10 ? 1 : -1];
typedef char SdkSpriteSampleExtendCheck[MEMBER_OFFSET(SdkSpriteSample, extendX) == 0x14 ? 1 : -1];
typedef char SdkSpriteSampleAngleCheck[MEMBER_OFFSET(SdkSpriteSample, angle) == 0x18 ? 1 : -1];
typedef char SdkSpriteSamplePivotCheck[MEMBER_OFFSET(SdkSpriteSample, pivotX) == 0x1C ? 1 : -1];
typedef char SdkSpriteSampleScaleCheck[MEMBER_OFFSET(SdkSpriteSample, scaleX) == 0x20 ? 1 : -1];
typedef char SdkSpriteSampleDepthCheck[MEMBER_OFFSET(SdkSpriteSample, depth) == 0x24 ? 1 : -1];
typedef char SdkSpriteSampleColorCheck[MEMBER_OFFSET(SdkSpriteSample, red) == 0x28 ? 1 : -1];

#endif
