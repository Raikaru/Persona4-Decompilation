#include "rw_game_device_internal.h"
#include "Kosaka/k_clump_draw_internal.h"
#include "include_asm.h"
#include "sdk_dbprt.h"
#include "sdk_task_registration.h"
#include "sdk_lbox_internal.h"
#include "type.h"
#include "rw/plcore/barenderstate.h"
#include "h_cdvd_internal.h"
#include "Kosaka/k_clump_internal.h"
typedef struct {
	s32 mode;               /* 0x00 file type (1: Sofdec, 2: MPEG video only, 3: video-only Sofdec; 2: no additional-info stream) */
	s32 max_bps;            /* 0x04 maximum bit rate */
	s32 max_width;          /* 0x08 */
	s32 max_height;         /* 0x0C */
	s32 max_skip;           /* 0x10 frames mwPlyGetCurFrm may skip to catch up (= decoded frame pool size) */
	s32 nsec;               /* 0x14 seconds of input buffering */
	void *work;                /* 0x18 user work for the component buffers (NULL: malloc/free callbacks) */
	s32 wksize;             /* 0x1C */
	s32 compo;              /* 0x20 requested component layout (0 / 0x101: additional-info sj used) */
	s32 buffmt;             /* 0x24 MwsfdBufFmt */
	s32 x28;
	s32 x2c;
} MWSFD_CRPRM;
typedef char MovieParametersSize[sizeof(MWSFD_CRPRM) == 0x30 ? 1 : -1];
struct RwSList;
typedef struct RwRaster RwRaster;
typedef s32 RwBool;

typedef s32 (*WindowRenderStateSet)(RwRenderState state, void *value);
/* Compatible with s32 (RwRenderState, void *) in C89: both arguments retain
 * their types under default promotions. The explicit argument conversions
 * at the save/restore calls retain retail's address-before-load evaluation. */
typedef s32 (*WindowRenderStateCall)();

extern s32 iGpffffb034;
extern s32 iGpffffbaf8;
extern s32 iGpffffbab4;
extern s32 iGpffffbab0;
extern s32 D_008E4B30[];
extern s32 D_008E4B34[];
extern s32 D_008E4B38[];
extern u8 D_008E4800[];
extern u8 D_008E4B50[];
extern u8 D_008E4D30[];
extern s32 iGpffffba98;
extern s32 iGpffffba9c;
extern u8 D_008E43C0[];
extern u8 D_008E43E4[];
extern s32 D_00922984[];
extern s32 D_00922980[];
extern s32 D_00922988[];
extern s32 D_00922934[];
extern s32 D_00922930[];
extern s32 D_0092293C[];
extern u8 *(*D_008873F8[])();
extern s32 D_00724B88;
extern s32 D_00724B8C;

extern void (*jtbl_008873FC[])();


extern void (*jtbl_008873EC[])(void *);
extern s32 iGpffffbae8;
extern s32 iGpffffbaec;
extern u8 D_0070B610[];

extern s32 D_00724BEC;
extern s32 D_00724BF0;

extern u8 *D_00724C08;

extern u8 D_007130E8[];
extern s32 D_00724130;

struct MovieNativeWork;
extern s32 RpSkyRenderStateSet(s32 state, void *value);
extern u8 D_00712670[];
extern s32 D_00724BF4;
extern u8 D_00800000[];
extern u16 D_008C0276[];
extern char iGpffffb020[3];
extern char iGpffffb024[2];
extern char iGpffffb028[6];
extern s32 uGpffffb230;
extern s32 D_00724BC8;
extern s32 D_00724BF8;
extern u32 D_00724BFC;
extern u8 *D_00724C00;
extern u8 *D_00724C04;
extern WindowRenderStateSet D_00887300[];
extern s32 (*D_00887304[])(RwRenderState state, void *value);
extern u8 D_008872E0[];
extern s32 iGpffffaf60;

/* Draw gates named for their observed consumers, relative to the bucket-8 gate.
 * Keep each signed word load and the shared bucket-2/sentinel-bucket-5 slot. */
#define MOVIE_DRAW_GATE_BUCKET2_AND_SENTINEL_BUCKET5 (*((s32 *)((u8 *)&iGpffffaf60 - 0x18)))
#define MOVIE_DRAW_GATE_BUCKET6 (*((s32 *)((u8 *)&iGpffffaf60 - 8)))
#define MOVIE_DRAW_GATE_BUCKET7 (*((s32 *)((u8 *)&iGpffffaf60 - 4)))
#define MOVIE_DRAW_GATE_BUCKET3 (*((s32 *)((u8 *)&iGpffffaf60 - 0x14)))
#define MOVIE_DRAW_GATE_BUCKET4 (*((s32 *)((u8 *)&iGpffffaf60 - 0x10)))
#define MOVIE_DRAW_GATE_NONSENTINEL_BUCKET5 (*((s32 *)((u8 *)&iGpffffaf60 - 0xC)))
#define MOVIE_DRAW_GATE_BUCKET10 (*((s32 *)((u8 *)&iGpffffaf60 + 8)))
#define MOVIE_DRAW_GATE_BUCKET9 (*((s32 *)((u8 *)&iGpffffaf60 + 4)))

extern void func_003c21e0(s32, s32 (*callback)(u8 *, s32 *), s32 *result);
extern u8 *func_003bfae0(s32);
extern s32 RwCameraFrustumTestSphere(s32, u8 *);
extern void movieNativeDrawPass1(u8 *bucket);
extern void movieNativeDrawPass2(u8 *bucket);
extern void movieNativeDrawPass3(u8 *bucket);

extern u32 iGpffffbb14;
extern u32 iGpffffbb10;
extern u32 iGpffffbb0c;
extern u32 iGpffffbb04;
/* sceMc2CheckAsync consumes the two command/result output pointers. */
extern s32 iGpffffba8c;
extern s32 iGpffffb198;
extern s32 iGpffffb194;
extern f32 iGpffffbb20;
extern f32 iGpffffbb1c;
extern f32 iGpffffbb24;
extern char D_007127D0[];
extern char D_00712950[];
extern char D_008E4900[];
extern char D_008E4A20[];
extern s32 D_00764BA4;
extern s32 D_00764BB8;
extern s32 D_00764BC0;
extern s32 D_008E4B20[];
extern s32 D_008E4B28[];
extern s32 D_00712490[];
extern s64 D_007615DC;
extern f32 fGpffff82fc;
extern f32 fGpffff84f0;
/* Same RwV3d tag and fields as the ring provider and RenderWare. */
#include "rw_types_internal.h"
typedef RwV3d Code46RingPoint;
extern void primCircleLine3D(const Code46RingPoint *center, f32 radius,
                         u8 *inputColors, f32 *inputMatrix, s32 inputPreserveState);
struct Data_00712508 {
    f32 field_0;
    f32 field_4;
    f32 field_8;
};
extern struct Data_00712508 D_00712508[] __attribute__((aligned(8)));
extern f32 fGpffff81f0;
typedef struct RwMatrixTag RwMatrix;
typedef enum RwOpCombineType {
    rwCOMBINEREPLACE = 0,
    rwCOMBINEPRECONCAT,
    rwCOMBINEPOSTCONCAT,
    rwOPCOMBINETYPEFORCEENUMSIZEINT = 0x7FFFFFFF
} RwOpCombineType;
extern RwMatrix *func_003e0680(RwMatrix *matrix, const RwV3d *axis,
                            f32 oneMinusCosine, f32 sine, RwOpCombineType combineOp);
extern u8 D_007130B8[];
extern f32 fGpffff8054;
extern f32 fGpffff8058;
extern f32 fGpffff805c;
extern f32 fGpffff8060;
extern f32 fGpffff8084;
extern f32 fGpffff81b0;
extern f32 fGpffff81b4;
extern f32 fGpffff81b8;
extern f32 fGpffff81bc;
extern f32 fGpffff81c0;
extern f32 fGpffff81c4;
extern f32 fGpffff81c8;
extern f32 fGpffff81cc;

typedef struct MovieNativeFrame {
    void *buffer;                 /* 0x00 */
    s32 displayFrame;              /* 0x04: copied from frameNumber by provider */
    s32 bufferFormat;              /* 0x08 */
    s32 width;                     /* 0x0c */
    s32 height;                    /* 0x10 */
    s32 macroblockWidth;           /* 0x14 */
    s32 macroblockHeight;          /* 0x18 */
    s32 pictureType;               /* 0x1c */
    s32 frameRate;                 /* 0x20 */
    s32 frameNumber;               /* 0x24 */
    s32 time;                      /* 0x28 */
    s32 timeUnit;                  /* 0x2c */
    s32 concatenation;             /* 0x30 */
    s32 frameInFile;               /* 0x34 */
    s32 timeInFile;                /* 0x38 */
    s32 errorCount;                /* 0x3c */
    s32 recoveryCount;             /* 0x40 */
    void *pictureUserData;         /* 0x44 */
    s32 pictureUserLength;         /* 0x48 */
    s32 frameType;                 /* 0x4c */
    u64 extension[7];              /* 0x50..0x87: seven native doubleword copies */
    void *supplementalData;        /* 0x88 */
    s32 supplementalLength;        /* 0x8c */
} MovieNativeFrame;
typedef unsigned int MovieQuadword __attribute__((mode(TI)));
typedef struct MovieVector3 { f32 x, y, z; } MovieVector3;
typedef struct MovieColorReal { f32 red, green, blue, alpha; } MovieColorReal;
typedef struct MovieVertexFields {
    MovieVector3 scrVertex;
    f32 camVertex_z, u, v, recipZ, pad1;
    MovieColorReal color;
    MovieVector3 objNormal;
    f32 pad2;
} MovieVertexFields;
typedef union MovieVertexOverlay {
    MovieVertexFields els;
    MovieQuadword qWords[4];
} MovieVertexOverlay;
typedef struct MovieSdkVertex { MovieVertexOverlay u; } MovieSdkVertex;
typedef struct MovieNativeWork {
    void *task;                    /* 0x000 */
    void *player;                  /* 0x004 */
    MWSFD_CRPRM parameters;         /* 0x008 */
    s32 playerStatus;              /* 0x038 */
    u32 field03c;
    MovieNativeFrame frame;        /* 0x040 */
    RwRaster *raster;              /* 0x0d0 */
    void *payload;                 /* 0x0d4 */
    s32 usesLoopPlayer;            /* 0x0d8 */
    u32 field0dc;
    MovieSdkVertex vertices[4]; /* 0x0e0 */
    u32 decoderWorkAddress;             /* 0x1e0 */
    s16 state;                     /* 0x1e4 */
    s16 field1e6;
    s16 field1e8;
    s16 movieIndex;                /* 0x1ea */
    s16 field1ec;
    s16 startupTicks;              /* 0x1ee */
    u32 field1f0;
    s32 field1f4;
    u32 field1f8;
    s32 ownsList;                  /* 0x1fc */
    void *imageBuffer;             /* 0x200 */
    s32 fadeOutFrames;             /* 0x204 */
    s32 fadeInFrames;              /* 0x208 */
    u32 field20c;
    s32 width;                     /* 0x210 */
    s32 height;                    /* 0x214 */
    void *path;                    /* 0x218 */
    u32 field21c;
} MovieNativeWork;
/* measured: pass 1 uses the same propagation setting as passes 2 and 3. */
#pragma opt_propagation off
/* Draw the first material bucket groups with their blend modes, frustum culling, and alpha
 * overrides. measured: retail code uses a typed bucket pointer and a fresh entry pointer on each
 * iteration. */
// FUN_00461560
void movieNativeDrawPass1(u8 *bucket)
{
    s32 savedVertexAlpha;
    s32 hasSentinel;
    s32 handle;
    u8 *record;
    u8 *object;
    u8 *objectB;
    u8 *objectC;
    u8 *objectD;
    u8 *nodeD;
    u8 *node;
    u8 *nodeB;
    u8 *nodeC;
    OtPrimitiveNode *drawBucket = (OtPrimitiveNode *)bucket;
    KClumpDrawEntry *drawEntry;

    record = (u8 *)((OtPrimitiveNode *)bucket)->primitive;
    if (record != NULL) {
        if ((drawBucket->reserved1A & 2) == 0) {
            {
                WindowRenderStateSet *table =
                    (WindowRenderStateSet *)(u32)D_00887300;
                table[0]((RwRenderState)(6), (void *)(1));
                table[0]((RwRenderState)(8), (void *)(1));
            }
        }
        RpSkyRenderStateSet(2, (void *)(0x44));
        RpSkyRenderStateSet(3, (void *)(0x717FB));
        node = (u8 *)((KClumpDrawBuckets *)record)->heads[2];
        goto loop_00461560_first_test;
loop_00461560_first_body:
        drawEntry = (KClumpDrawEntry *)node;
        if (RwCameraFrustumTestSphere(*(s32 *)D_008872E0,
                          func_003bfae0((s32)((KClumpDrawEntry *)node)->atomic)) != 0) {
            if (drawEntry->disableVertexAlpha == 1) {
                rwGlobals.device.getRenderState((RwRenderState)(0xE), (void *)(&savedVertexAlpha));
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(0));
            }
            if (MOVIE_DRAW_GATE_BUCKET2_AND_SENTINEL_BUCKET5 == 1) {
                object = (u8 *)((KClumpDrawEntry *)node)->atomic;
                ((void (*)(u8 *))(((struct RpAtomic *)object)->renderCallBack))(object);
            }
            if (((KClumpDrawEntry *)node)->disableVertexAlpha == 1) {
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(savedVertexAlpha));
            }
        }
        node = (u8 *)((KClumpDrawEntry *)node)->next;
loop_00461560_first_test:
        if (node != NULL) {
            goto loop_00461560_first_body;
        }
        nodeB = (u8 *)((KClumpDrawBuckets *)record)->heads[5];
        goto loop_00461560_second_test;
loop_00461560_second_body:
        drawEntry = (KClumpDrawEntry *)nodeB;
        hasSentinel = 0;
        handle = (s32)((struct RpAtomic *)((u8 *)((KClumpDrawEntry *)nodeB)->atomic))->geometry;
        if (handle != 0) {
            func_003c21e0(handle, K_Clump_CheckSentinelFrameCb, &hasSentinel);
            if (((KClumpDrawEntry *)nodeB)->unk14 >= 1.0f && hasSentinel != 0 &&
                RwCameraFrustumTestSphere(*(s32 *)D_008872E0,
                              func_003bfae0((s32)((KClumpDrawEntry *)nodeB)->atomic)) != 0) {
                if (drawEntry->disableVertexAlpha == 1) {
                    rwGlobals.device.getRenderState((RwRenderState)(0xE), (void *)(&savedVertexAlpha));
                    rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(0));
                }
                if (MOVIE_DRAW_GATE_BUCKET2_AND_SENTINEL_BUCKET5 == 1) {
                    objectB = (u8 *)((KClumpDrawEntry *)nodeB)->atomic;
                    ((void (*)(u8 *))(((struct RpAtomic *)objectB)->renderCallBack))(objectB);
                }
                if (((KClumpDrawEntry *)nodeB)->disableVertexAlpha == 1) {
                    rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(savedVertexAlpha));
                }
            }
        }
        nodeB = (u8 *)((KClumpDrawEntry *)nodeB)->next;
loop_00461560_second_test:
        if (nodeB != NULL) {
            goto loop_00461560_second_body;
        }
        if ((drawBucket->reserved1A & 2) == 0) {
            {
                WindowRenderStateSet *table =
                    (WindowRenderStateSet *)(u32)D_00887300;
                table[0]((RwRenderState)(6), (void *)(1));
                table[0]((RwRenderState)(8), (void *)(0));
            }
        }
        RpSkyRenderStateSet(2, (void *)(0x44));
        RpSkyRenderStateSet(3, (void *)(0x717FB));
        nodeC = (u8 *)((KClumpDrawBuckets *)record)->heads[6];
        goto loop_00461560_third_test;
loop_00461560_third_body:
        drawEntry = (KClumpDrawEntry *)nodeC;
        if (RwCameraFrustumTestSphere(*(s32 *)D_008872E0,
                          func_003bfae0((s32)((KClumpDrawEntry *)nodeC)->atomic)) != 0) {
            if (drawEntry->disableVertexAlpha == 1) {
                rwGlobals.device.getRenderState((RwRenderState)(0xE), (void *)(&savedVertexAlpha));
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(0));
            }
            if (MOVIE_DRAW_GATE_BUCKET6 == 1) {
                objectC = (u8 *)((KClumpDrawEntry *)nodeC)->atomic;
                ((void (*)(u8 *))(((struct RpAtomic *)objectC)->renderCallBack))(objectC);
            }
            if (((KClumpDrawEntry *)nodeC)->disableVertexAlpha == 1) {
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(savedVertexAlpha));
            }
        }
        nodeC = (u8 *)((KClumpDrawEntry *)nodeC)->next;
loop_00461560_third_test:
        if (nodeC != NULL) {
            goto loop_00461560_third_body;
        }
        if ((((OtPrimitiveNode *)bucket)->reserved1A & 2) == 0) {
            {
                WindowRenderStateSet *table =
                    (WindowRenderStateSet *)(u32)D_00887300;
                table[0]((RwRenderState)(6), (void *)(1));
                table[0]((RwRenderState)(8), (void *)(1));
            }
        }
        RpSkyRenderStateSet(2, (void *)(0x44));
        RpSkyRenderStateSet(3, (void *)(0x715FB));
        nodeD = (u8 *)((KClumpDrawBuckets *)record)->heads[7];
        goto loop_00461560_fourth_test;
loop_00461560_fourth_body:
        drawEntry = (KClumpDrawEntry *)nodeD;
        if (RwCameraFrustumTestSphere(*(s32 *)D_008872E0,
                          func_003bfae0((s32)((KClumpDrawEntry *)nodeD)->atomic)) != 0) {
            if (drawEntry->disableVertexAlpha == 1) {
                rwGlobals.device.getRenderState((RwRenderState)(0xE), (void *)(&savedVertexAlpha));
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(0));
            }
            if (MOVIE_DRAW_GATE_BUCKET7 == 1) {
                objectD = (u8 *)((KClumpDrawEntry *)nodeD)->atomic;
                ((void (*)(u8 *))(((struct RpAtomic *)objectD)->renderCallBack))(objectD);
            }
            if (((KClumpDrawEntry *)nodeD)->disableVertexAlpha == 1) {
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(savedVertexAlpha));
            }
        }
        nodeD = (u8 *)((KClumpDrawEntry *)nodeD)->next;
loop_00461560_fourth_test:
        if (nodeD != NULL) {
            goto loop_00461560_fourth_body;
        }
    }
}

/* Draw the middle bucket group, excluding clumps with sentinel frames. */
// FUN_00461A40
void movieNativeDrawPass2(u8 *bucket)
{
    s32 savedVertexAlpha;
    s32 hasSentinel;
    s32 handle;
    u8 *record;
    u8 *object;
    u8 *node;
    WindowRenderStateSet *table;
    KClumpDrawEntry *drawEntry;

    record = (u8 *)((OtPrimitiveNode *)bucket)->primitive;
    if (record != NULL) {
        if ((((OtPrimitiveNode *)bucket)->reserved1A & 2) == 0) {
            table = D_00887300;
            table[0]((RwRenderState)(6), (void *)(1));
            table[0]((RwRenderState)(8), (void *)(0));
        }
        RpSkyRenderStateSet(2, (void *)(0x44));
        RpSkyRenderStateSet(3, (void *)(0x717FB));
        node = (u8 *)((KClumpDrawBuckets *)record)->heads[8];
        goto loop_00461A40_test;
loop_00461A40_body:
        drawEntry = (KClumpDrawEntry *)node;
        hasSentinel = 0;
        handle = (s32)((struct RpAtomic *)((u8 *)((KClumpDrawEntry *)node)->atomic))->geometry;
        if (handle != 0) {
            func_003c21e0(handle, K_Clump_CheckSentinelFrameCb, &hasSentinel);
            if ((hasSentinel != 1) &&
                (RwCameraFrustumTestSphere(*(s32 *)D_008872E0,
                               func_003bfae0((s32)((KClumpDrawEntry *)node)->atomic)) != 0)) {
                if (drawEntry->disableVertexAlpha == 1) {
                    rwGlobals.device.getRenderState((RwRenderState)(0xE), (void *)(&savedVertexAlpha));
                    rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(0));
                }
                if (iGpffffaf60 == 1) {
                    object = (u8 *)((KClumpDrawEntry *)node)->atomic;
                    ((void (*)(u8 *))(((struct RpAtomic *)object)->renderCallBack))(object);
                }
                if (((KClumpDrawEntry *)node)->disableVertexAlpha == 1) {
                    rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(savedVertexAlpha));
                }
            }
        }
        node = (u8 *)((KClumpDrawEntry *)node)->next;
loop_00461A40_test:
        if (node != NULL) {
            goto loop_00461A40_body;
        }
    }
}

/* Draw the remaining material groups with their blend modes and sentinel checks. */
// FUN_00461BE0
void movieNativeDrawPass3(u8 *bucket)
{
    s32 savedVertexAlpha;
    s32 hasSentinel;
    s32 handle;
    u8 *record;
    u8 *object;
    u8 *objectB;
    u8 *objectC;
    u8 *objectD;
    u8 *objectE;
    u8 *nodeE;
    u8 *node;
    u8 *nodeB;
    u8 *nodeC;
    u8 *nodeD;
    OtPrimitiveNode *drawBucket = (OtPrimitiveNode *)bucket;
    KClumpDrawEntry *drawEntry;

    record = (u8 *)((OtPrimitiveNode *)bucket)->primitive;
    if (record != NULL) {
        if ((drawBucket->reserved1A & 2) == 0) {
            {
                WindowRenderStateSet *table =
                    (WindowRenderStateSet *)(u32)D_00887300;
                table[0]((RwRenderState)(6), (void *)(1));
                table[0]((RwRenderState)(8), (void *)(1));
            }
        }
        RpSkyRenderStateSet(2, (void *)(0x44));
        RpSkyRenderStateSet(3, (void *)(0x715FB));
        node = (u8 *)((KClumpDrawBuckets *)record)->heads[3];
        goto loop_00461BE0_first_test;
loop_00461BE0_first_body:
        drawEntry = (KClumpDrawEntry *)node;
        if (RwCameraFrustumTestSphere(*(s32 *)D_008872E0,
                          func_003bfae0((s32)((KClumpDrawEntry *)node)->atomic)) != 0) {
            if (drawEntry->disableVertexAlpha == 1) {
                rwGlobals.device.getRenderState((RwRenderState)(0xE), (void *)(&savedVertexAlpha));
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(0));
            }
            if (MOVIE_DRAW_GATE_BUCKET3 == 1) {
                object = (u8 *)((KClumpDrawEntry *)node)->atomic;
                ((void (*)(u8 *))(((struct RpAtomic *)object)->renderCallBack))(object);
            }
            if (((KClumpDrawEntry *)node)->disableVertexAlpha == 1) {
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(savedVertexAlpha));
            }
        }
        node = (u8 *)((KClumpDrawEntry *)node)->next;
loop_00461BE0_first_test:
        if (node != NULL) {
            goto loop_00461BE0_first_body;
        }
        RpSkyRenderStateSet(2, (void *)(0x44));
        RpSkyRenderStateSet(3, (void *)(0x735FB));
        nodeB = (u8 *)((KClumpDrawBuckets *)record)->heads[4];
        goto loop_00461BE0_second_test;
loop_00461BE0_second_body:
        drawEntry = (KClumpDrawEntry *)nodeB;
        if (RwCameraFrustumTestSphere(*(s32 *)D_008872E0,
                          func_003bfae0((s32)((KClumpDrawEntry *)nodeB)->atomic)) != 0) {
            if (drawEntry->disableVertexAlpha == 1) {
                rwGlobals.device.getRenderState((RwRenderState)(0xE), (void *)(&savedVertexAlpha));
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(0));
            }
            if (MOVIE_DRAW_GATE_BUCKET4 == 1) {
                objectB = (u8 *)((KClumpDrawEntry *)nodeB)->atomic;
                ((void (*)(u8 *))(((struct RpAtomic *)objectB)->renderCallBack))(objectB);
            }
            if (((KClumpDrawEntry *)nodeB)->disableVertexAlpha == 1) {
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(savedVertexAlpha));
            }
        }
        nodeB = (u8 *)((KClumpDrawEntry *)nodeB)->next;
loop_00461BE0_second_test:
        if (nodeB != NULL) {
            goto loop_00461BE0_second_body;
        }
        if ((((OtPrimitiveNode *)bucket)->reserved1A & 2) == 0) {
            {
                WindowRenderStateSet *table =
                    (WindowRenderStateSet *)(u32)D_00887300;
                table[0]((RwRenderState)(6), (void *)(1));
                table[0]((RwRenderState)(8), (void *)(0));
            }
        }
        RpSkyRenderStateSet(2, (void *)(0x44));
        RpSkyRenderStateSet(3, (void *)(0x717FB));
        nodeC = (u8 *)((KClumpDrawBuckets *)record)->heads[5];
        goto loop_00461BE0_third_test;
loop_00461BE0_third_body:
        drawEntry = (KClumpDrawEntry *)nodeC;
        hasSentinel = 0;
        handle = (s32)((struct RpAtomic *)((u8 *)((KClumpDrawEntry *)nodeC)->atomic))->geometry;
        if (handle != 0) {
            func_003c21e0(handle, K_Clump_CheckSentinelFrameCb, &hasSentinel);
            if (hasSentinel == 0 &&
                RwCameraFrustumTestSphere(*(s32 *)D_008872E0,
                              func_003bfae0((s32)((KClumpDrawEntry *)nodeC)->atomic)) != 0) {
                if (drawEntry->disableVertexAlpha == 1) {
                    rwGlobals.device.getRenderState((RwRenderState)(0xE), (void *)(&savedVertexAlpha));
                    rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(0));
                }
                if (MOVIE_DRAW_GATE_NONSENTINEL_BUCKET5 == 1) {
                    objectC = (u8 *)((KClumpDrawEntry *)nodeC)->atomic;
                    ((void (*)(u8 *))(((struct RpAtomic *)objectC)->renderCallBack))(objectC);
                }
                if (((KClumpDrawEntry *)nodeC)->disableVertexAlpha == 1) {
                    rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(savedVertexAlpha));
                }
            }
        }
        nodeC = (u8 *)((KClumpDrawEntry *)nodeC)->next;
loop_00461BE0_third_test:
        if (nodeC != NULL) {
            goto loop_00461BE0_third_body;
        }
        RpSkyRenderStateSet(2, (void *)(0x42));
        RpSkyRenderStateSet(3, (void *)(0x71801));
        nodeD = (u8 *)((KClumpDrawBuckets *)record)->heads[10];
        goto loop_00461BE0_fourth_test;
loop_00461BE0_fourth_body:
        drawEntry = (KClumpDrawEntry *)nodeD;
        if (RwCameraFrustumTestSphere(*(s32 *)D_008872E0,
                          func_003bfae0((s32)((KClumpDrawEntry *)nodeD)->atomic)) != 0) {
            if (drawEntry->disableVertexAlpha == 1) {
                rwGlobals.device.getRenderState((RwRenderState)(0xE), (void *)(&savedVertexAlpha));
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(0));
            }
            if (MOVIE_DRAW_GATE_BUCKET10 == 1) {
                objectD = (u8 *)((KClumpDrawEntry *)nodeD)->atomic;
                ((void (*)(u8 *))(((struct RpAtomic *)objectD)->renderCallBack))(objectD);
            }
            if (((KClumpDrawEntry *)nodeD)->disableVertexAlpha == 1) {
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(savedVertexAlpha));
            }
        }
        nodeD = (u8 *)((KClumpDrawEntry *)nodeD)->next;
loop_00461BE0_fourth_test:
        if (nodeD != NULL) {
            goto loop_00461BE0_fourth_body;
        }
        RpSkyRenderStateSet(2, (void *)(0x48));
        RpSkyRenderStateSet(3, (void *)(0x71801));
        nodeE = (u8 *)((KClumpDrawBuckets *)record)->heads[9];
        goto loop_00461BE0_fifth_test;
loop_00461BE0_fifth_body:
        drawEntry = (KClumpDrawEntry *)nodeE;
        if (RwCameraFrustumTestSphere(*(s32 *)D_008872E0,
                          func_003bfae0((s32)((KClumpDrawEntry *)nodeE)->atomic)) != 0) {
            if (drawEntry->disableVertexAlpha == 1) {
                rwGlobals.device.getRenderState((RwRenderState)(0xE), (void *)(&savedVertexAlpha));
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(0));
            }
            if (MOVIE_DRAW_GATE_BUCKET9 == 1) {
                objectE = (u8 *)((KClumpDrawEntry *)nodeE)->atomic;
                ((void (*)(u8 *))(((struct RpAtomic *)objectE)->renderCallBack))(objectE);
            }
            if (((KClumpDrawEntry *)nodeE)->disableVertexAlpha == 1) {
                rwGlobals.device.setRenderState((RwRenderState)(0xE), (void *)(savedVertexAlpha));
            }
        }
        nodeE = (u8 *)((KClumpDrawEntry *)nodeE)->next;
loop_00461BE0_fifth_test:
        if (nodeE != NULL) {
            goto loop_00461BE0_fifth_body;
        }
    }
}

