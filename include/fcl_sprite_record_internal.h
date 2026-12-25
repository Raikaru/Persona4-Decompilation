#ifndef FCL_SPRITE_RECORD_INTERNAL_H
#define FCL_SPRITE_RECORD_INTERNAL_H

#include "type.h"
#include "fcl_draw_types.h"
#include "fcl_color.h"
#include "fcl_bounds_packet.h"
#include "member_access.h"

/* The five transition channels occupy 0xF0 bytes, copied as a unit by fclSpriteUpdateTweens
 * callers. */
typedef struct FclSpriteAnimation {
    s16 flags;
    u8 pad02[2];
    f32 depth;
    u8 pad08[0x10];
    FclVec2 positionStart;
    FclVec2 positionEnd;
    FclVec2 position;
    s16 positionDuration;
    s16 positionElapsed;
    s16 positionDelay;
    s8 positionMode;
    s8 positionReverse;
    u8 pad38[0x20];
    s16 alphaDuration;
    s16 alphaElapsed;
    u8 alphaStart;
    u8 alphaEnd;
    u8 alpha;
    u8 pad5F;
    s16 alphaDelay;
    s8 alphaMode;
    s8 alphaReverse;
    u8 pad64[9];
    FclDrawColor colorStart;
    FclDrawColor colorEnd;
    FclDrawColor color;
    u8 pad79;
    s16 colorDuration;
    s16 colorElapsed;
    s16 colorDelay;
    s8 colorMode;
    s8 colorReverse;
    s16 scaleDuration;
    s16 scaleElapsed;
    u8 pad86[2];
    union { f32 value; s32 bits; } scaleXStart;
    union { f32 value; s32 bits; } scaleXEnd;
    union { f32 value; s32 bits; } scaleX;
    union { f32 value; s32 bits; } scaleYStart;
    union { f32 value; s32 bits; } scaleYEnd;
    union { f32 value; s32 bits; } scaleY;
    s16 scaleDelay;
    s8 scaleMode;
    s8 scaleReverse;
    u8 padA4[0x14];
    union { f32 value; s32 bits; } valueStart;
    union { f32 value; s32 bits; } valueEnd;
    union { f32 value; s32 bits; } value;
    s16 valueElapsed;
    s16 valueDuration;
    s16 valueDelay;
    s8 valueMode;
    s8 valueReverse;
    u8 padCC[0x14];
    s16 pulseElapsed;
    u8 padE2[6];
    f32 bounceHeight;
    s16 bounceElapsed;
    s16 bounceDuration;
} FclSpriteAnimation;

/* Draw tasks allocate one 0x100-byte record. Pools prefix an array of
   exactly the same records with the shared resource word. */
typedef struct FclSpriteRecord {
    union { u32 id; s32 signedId; void *pointer; } resource;
    s16 id;
    u8 pad06[2];
    union { s32 word; u32 unsignedWord; } order;
    s16 halfWidth;
    s16 halfHeight;
    FclSpriteAnimation animation;
} FclSpriteRecord;

/* Quad vertices are 0x40-byte render packets. Both panel and list draws
   write positions, texture coordinates, reciprocal scale and float RGBA. */
typedef struct FclQuadVertex {
    f32 x;
    f32 y;
    f32 depth;
    u8 pad0C[4];
    f32 u;
    f32 v;
    f32 reciprocalScale;
    u8 pad1C[4];
    union { f32 value; s32 bits; } red;
    union { f32 value; s32 bits; } green;
    union { f32 value; s32 bits; } blue;
    f32 alpha;
    u8 pad30[0x10];
} FclQuadVertex;

typedef struct FclSpritePanel {
    FclVec2 position;
    union {
        FclBoundsPacket bounds;
        struct { u8 pad08[8]; s32 width; s32 height; };
    };
    f32 depth;
    u8 pad1C[4];
    FclQuadVertex vertices[4];
    s32 order;
    u8 hidden;
    u8 alpha;
    u8 pad126[0xA];
} FclSpritePanel;

typedef char FclSpriteAnimationSize[sizeof(FclSpriteAnimation) == 0xF0 ? 1 : -1];
typedef char FclSpriteRecordSize[sizeof(FclSpriteRecord) == 0x100 ? 1 : -1];
typedef char FclSpritePanelSize[sizeof(FclSpritePanel) == 0x130 ? 1 : -1];
typedef char FclSpriteRecordScaleXOffsetCheck[MEMBER_OFFSET(FclSpriteRecord, animation.scaleX) == 0xA0 ? 1 : -1];
typedef char FclSpriteRecordScaleYOffsetCheck[MEMBER_OFFSET(FclSpriteRecord, animation.scaleY) == 0xAC ? 1 : -1];
typedef char FclSpriteRecordColorReverseOffsetCheck[MEMBER_OFFSET(FclSpriteRecord, animation.colorReverse) == 0x91 ? 1 : -1];
typedef char FclSpriteRecordValueOffsetCheck[MEMBER_OFFSET(FclSpriteRecord, animation.value) == 0xD0 ? 1 : -1];
typedef char FclSpritePanelBoundsOffsetCheck[MEMBER_OFFSET(FclSpritePanel, bounds) == 8 ? 1 : -1];
typedef char FclSpritePanelOrderOffsetCheck[MEMBER_OFFSET(FclSpritePanel, order) == 0x120 ? 1 : -1];
typedef char FclSpritePanelHiddenOffsetCheck[MEMBER_OFFSET(FclSpritePanel, hidden) == 0x124 ? 1 : -1];

#endif
