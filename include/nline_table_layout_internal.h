#ifndef NLINE_TABLE_LAYOUT_INTERNAL_H
#define NLINE_TABLE_LAYOUT_INTERNAL_H

#include "type.h"
#include "fcl_draw_types.h"
#include "member_access.h"

/* The live 0x16A0-byte table is initialized in nLine.c and consumed by
 * nLineDrawLayers. Preserve the distinct byte views of vertex buffers. */
/* Each nLine layer occupies one immediate-mode vertex. */
typedef struct NLineVertex {
    f32 x, y, z;
    u8 padC[0xC];
    f32 reciprocal;
    u8 pad1C[4];
    f32 red, green, blue, alpha;
    u8 pad30[0x10];
} NLineVertex;

typedef union NLineValue { f32 value; s32 bits; u32 unsignedBits; } NLineValue;
typedef struct NLineRecord {
    NLineValue targetX, targetY;
    NLineValue x, y;
    NLineValue deltaX, deltaY;
    NLineValue startX, startY;
    NLineValue targetAlpha, alpha, deltaAlpha, startAlpha;
    NLineValue targetExtent, extent, deltaExtent, startExtent, midExtent;
    s32 midpointReached;
    s16 colorIndex;
    u8 pad4A[2];
    NLineValue startFrame, endFrame;
} NLineRecord;
/* Vertex buffers are byte-addressed because nLineSetLayer owns their 0x40-byte native layout. */
typedef struct NLineBatch {
    u8 frameVertices[4 * sizeof(NLineVertex)];
    u8 triangleVertices[4 * sizeof(NLineVertex)];
    u8 effectVertices[4 * sizeof(NLineVertex)];
    s32 triangleEnabled;
    u8 alpha;
    u8 pad305;
    s16 effect;
    s16 style;
    s16 hiddenLayer;
    FclVec2 origin;
    u8 pad314[0xC];
    u8 decorationVertices[51 * sizeof(NLineVertex)];
    s16 vertexCount;
    u8 padFE2[0xE];
} NLineBatch;
typedef struct NLineTable {
    NLineRecord records[20];
    NLineBatch batch;
    s32 setIndex;
    s16 elapsed;
    u8 pad1686[2];
    f32 duration;
    f32 unk168C;
    s32 immediate;
    s32 active;
    u8 pad1698[8];
} NLineTable;
typedef char NLineRecordSize[sizeof(NLineRecord) == 0x54 ? 1 : -1];
typedef char NLineTableSize[sizeof(NLineTable) == 0x16A0 ? 1 : -1];

typedef char NLineVertexSize[sizeof(NLineVertex) == 0x40 ? 1 : -1];
typedef char NLineTriangleOffset[MEMBER_OFFSET(NLineTable, batch.triangleVertices) == 0x790 ? 1 : -1];
typedef char NLineEnabledOffset[MEMBER_OFFSET(NLineTable, batch.triangleEnabled) == 0x990 ? 1 : -1];
typedef char NLineAlphaOffset[MEMBER_OFFSET(NLineTable, batch.alpha) == 0x994 ? 1 : -1];
typedef char NLineOriginOffset[MEMBER_OFFSET(NLineTable, batch.origin) == 0x99C ? 1 : -1];

#endif
