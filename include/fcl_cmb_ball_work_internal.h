#ifndef FCL_CMB_BALL_WORK_INTERNAL_H
#define FCL_CMB_BALL_WORK_INTERNAL_H

#include "type.h"
#include "fcl_color.h"
#include "fcl_draw_types.h"
#include "member_access.h"

/* PrimQueueDrawPrimitive uses four 0x40-byte vertices per ball. UVs are
 * written as IEEE-754 words (0 or 0x3F800000) before submission. */
typedef struct {
    f32 x, y, z;
    u8 pad0C[4];
    s32 uBits, vBits;
    f32 reciprocalDepth;
    u8 pad1C[4];
    f32 red, green, blue, alpha;
    u8 pad30[0x10];
} FclBallVertex;
typedef FclBallVertex FclBallQuad[4];
typedef char FclBallVertexSizeCheck[sizeof(FclBallVertex) == 0x40 ? 1 : -1];
typedef char FclBallQuadSizeCheck[sizeof(FclBallQuad) == 0x100 ? 1 : -1];
/* The allocator reserves 0xF10 bytes. Fourteen 0x100-byte quad packets
 * precede the animation fields; drawPacket is reset before queue traversal. */
typedef struct {
    s16 drawOrder, drawPacket;
    u8 pad04[0xC];
    FclBallQuad quads[14];
    s16 flags;
    u8 padE12[2];
    f32 depth;
    u8 padE18[0x20];
    FclVec2 position;
    u8 padE40[0x28];
    s16 alphaDuration, alphaFrame;
    u8 startAlpha, endAlpha, alpha;
    u8 padE6F;
    s16 alphaDelay;
    s8 easeMode, alphaLoop;
    u8 padE74[0x8C];
    s8 colorMode;
    u8 padF01[0xF];
} FclCmbBall;
typedef char FclCmbBallSizeCheck[sizeof(FclCmbBall) == 0xF10 ? 1 : -1];

/* fclCombineSlotRecord exposes an interior pointer at +0x104. The slot
 * allocator writes flags/order; the renderer reads the current position,
 * depth, color, alpha and geometry dimensions. The menu also writes the
 * independent start/end positions and four-byte color. */
typedef struct FclCmbBallSlotState {
    s16 flags;
    u8 pad02[2];
    f32 depth;
    u8 pad08[0x10];
    FclVec2 positionStart;
    FclVec2 positionEnd;
    FclVec2 position;
    u8 pad30[0x2E];
    u8 alpha;
    u8 pad5F[0x16];
    FclDrawColor color;
    u8 pad79[0x17];
    f32 width;
    u8 pad94[8];
    f32 height;
    u8 padA0[0x5C];
} FclCmbBallSlotState;

typedef struct FclCmbBallSlot {
    FclBallVertex vertices[4];
    s16 order;
    u8 pad102[2];
    FclCmbBallSlotState state;
} FclCmbBallSlot;

typedef struct FclCmbBallSlots {
    FclCmbBallSlot slots[12];
    union { s8 signedCount; u8 count; };
    u8 pad1801[0xF];
} FclCmbBallSlots;

typedef char FclCmbBallSlotStateSizeCheck[sizeof(FclCmbBallSlotState) == 0xFC ? 1 : -1];
typedef char FclCmbBallSlotSizeCheck[sizeof(FclCmbBallSlot) == 0x200 ? 1 : -1];
typedef char FclCmbBallSlotsSizeCheck[sizeof(FclCmbBallSlots) == 0x1810 ? 1 : -1];
typedef char FclCmbBallSlotStateOffsetCheck[MEMBER_OFFSET(FclCmbBallSlot, state) == 0x104 ? 1 : -1];
typedef char FclCmbBallSlotColorOffsetCheck[MEMBER_OFFSET(FclCmbBallSlot, state.color) == 0x179 ? 1 : -1];
typedef char FclCmbBallSlotWidthOffsetCheck[MEMBER_OFFSET(FclCmbBallSlot, state.width) == 0x194 ? 1 : -1];
typedef char FclCmbBallSlotHeightOffsetCheck[MEMBER_OFFSET(FclCmbBallSlot, state.height) == 0x1A0 ? 1 : -1];
typedef char FclCmbBallColorModeOffsetCheck[MEMBER_OFFSET(FclCmbBall, colorMode) == 0xF00 ? 1 : -1];

#endif
