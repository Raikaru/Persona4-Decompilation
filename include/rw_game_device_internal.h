#ifndef RW_GAME_DEVICE_INTERNAL_H
#define RW_GAME_DEVICE_INTERNAL_H

#include "type.h"

/* Game-side view shared by the first-party primitive translation units. */
typedef struct P4GameIm2DVertex RwIm2DVertex;

typedef enum
{
    rwRENDERSTATETEXTURERASTER = 1,
    rwRENDERSTATEZTESTENABLE = 6,
    rwRENDERSTATESHADEMODE = 7,
    rwRENDERSTATEZWRITEENABLE = 8,
    rwRENDERSTATEVERTEXALPHAENABLE = 12,
    rwRENDERSTATEFOGENABLE = 14,
    rwRENDERSTATECULLMODE = 20,
} RwRenderState;

typedef enum
{
    rwPRIMTYPENAPRIMTYPE,
    rwPRIMTYPELINELIST,
    rwPRIMTYPEPOLYLINE,
    rwPRIMTYPETRILIST,
    rwPRIMTYPETRISTRIP,
    rwPRIMTYPETRIFAN,
    rwPRIMTYPEPOINTLIST,
} RwPrimitiveType;

typedef int (*RwRenderStateSetFunc)(RwRenderState renderState, void* val);
typedef int (*RwRenderStateGetFunc)(RwRenderState renderState, void* val);
typedef int (*RwIm2DRenderPrimitiveFunction)(RwPrimitiveType primType, RwIm2DVertex* vertices, int numVertices);

// rwGlobals lives at 0x008872d8 in P4 retail; device slots:
// zBufferFar 0x20, zBufferNear 0x24, setRenderState 0x28,
// getRenderState 0x2c, fpIm2DRenderPrimitive 0x38.
typedef struct
{
    u8 unkData0[0x10];                             // 0x00
    f32 zBufferFar;                                // 0x10
    f32 zBufferNear;                               // 0x14
    RwRenderStateSetFunc setRenderState;           // 0x18
    RwRenderStateGetFunc getRenderState;           // 0x1c
    u8 unkData1[0x08];                             // 0x20
    RwIm2DRenderPrimitiveFunction fpIm2DRenderPrimitive; // 0x28
    u8 unkData2[0x10];                             // 0x2c
} RwDevice;

typedef struct
{
    u8 unkData0[0x10];                             // 0x00
    RwDevice device;                               // 0x10
    u8 unkData1[0x04];
} RwGlobals;

extern RwGlobals rwGlobals;

#endif
