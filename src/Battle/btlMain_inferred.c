#include "member_access.h"
#include "rw_camera_internal.h"
#include "list_item_internal.h"
#include "rw_geometry_internal.h"
#include "btl_equipment_count_internal.h"
#include "model_callbacks_internal.h"
#include "btl_camera_palette_internal.h"
#include "effect_geometry_internal.h"
#include "btl_motion_internal.h"
#include "effect_instance_internal.h"
#include "include_asm.h"
#include "type.h"
#include "btl_camera_sequence_internal.h"

#include "rw_types_internal.h"
#include "btl_skill_internal.h"
#include "btl_target_state_packet_internal.h"
#include "btl_packet_create_internal.h"
#include "btl_formation_internal.h"
#include "btl_effect_internal.h"
typedef struct KwlnTask KwlnTask;
typedef struct BtlUnit BtlUnit;
typedef struct BtlPacket BtlPacket;
typedef struct DatUnitEc DatUnitEc;
typedef struct DatUnit DatUnit;
typedef struct BtlAction BtlAction;
extern void (*D_00887300[])();
extern s32 iGpffffb3ac;
extern u8 *iGpffffb3e0;
extern void (*jtbl_008873EC[])(void *);
extern f32 D_00922CA0[];
extern f32 D_00922CA4[];
extern f32 D_00922CA8[];
extern f32 D_00922CAC[];
extern f32 D_00922CB0[];
extern f32 D_00922CB4[];
extern f32 D_00922CB8[];
extern f32 D_00922CBC[];
extern s32 D_00922CC0[];

extern u8 *D_0076449C;
extern u32 btlColorBlendPacketUpdate(void *work);
extern u8 *btlPacketAlloc(s32 packetType, s32 workSize);
extern u32 btlQuatMatrixPacketUpdate(void *work);
extern u8 D_005F7180[];
extern u8 D_005F7184[];
extern u8 D_005F7000[];

extern u8 D_005F6FE8[];
extern void *(*jtbl_008873E8[])(u32 size, u32 align);
extern void (*D_005F6E20[])(u8 *arg0);
extern u32 iGpffffa0b8;
extern u8 D_005FB400[];
extern void *SceneDraw_GetList4Matrix(void);
extern u16 D_008C024C[];
extern u16 D_008C024E[];
extern u8 D_0060A0E0[];
extern f32 fGpffff82f8;
extern f32 fGpffff80c8;
extern f32 fGpffff8430;
extern f32 fGpffff8048;
extern u8 D_005F74C0[];
extern u8 D_005F72B0[];
extern f32 fGpffff8314;
extern f32 fGpffff8318;
extern f32 fGpffff831c;
extern f32 fGpffff8320;
extern f32 fGpffff8324;
extern f32 fGpffff8328;
extern f32 fGpffff832c;
extern f32 fGpffff8184;
extern f32 fGpffff8104;
extern f32 fGpffff8054;
extern f32 fGpffff8058;
extern f32 fGpffff805c;
extern f32 fGpffff8060;
extern f32 fGpffff8108;


#pragma push
#pragma pop

typedef struct { u8 r; u8 g; u8 b; u8 a; } BlendColor;
typedef struct ColorBlendWork {
    union { BlendColor target; s32 targetPacked; };
    BlendColor start;
    u32 frames;
    u32 frame;
} ColorBlendWork;
/* Packet 0x60A allocates 0x28 bytes, with two quaternions and frame counters. */
typedef struct BtlQuatMatrixWork {
    f32 rotationX, rotationY, rotationZ, rotationW;
    f32 initialX, initialY, initialZ, initialW;
    u32 totalFrames;
    u32 currentFrame;
} BtlQuatMatrixWork;
/* Blend normalized channel endpoints and round the result back to a color byte. */
static inline u8 btlMainBlendChannel(u8 start, u8 target, f32 t, f32 inv)
{
    f32 s = (1.0f / 255.0f) * (f32)start;
    f32 e = (1.0f / 255.0f) * (f32)target;
    f32 m = s * inv + e * t;
    return ((s32)(m * 255.0f + 0.5f)) & 0xFF;
}
struct RwV3d;
#pragma push
#pragma pop
#pragma push
#pragma pop
#pragma push
#pragma pop
#pragma push
#pragma pop
#pragma push
#pragma pop
/* Blend the current window RGBA toward the packet color, rounding each normalized channel back to a
 * byte. The 1/255 scale is a pooled literal, and the start colour is copied as one struct. */
// FUN_001BA0E0
u32 btlColorBlendPacketUpdate(void *work)
{
    extern u8 *kwlnGetColorRgb(void);
    extern void kwlnSetColorRgba(u8 red, u8 green, u8 blue, u8 alpha);
    f32 t;
    f32 inv;
    u8 r;
    u8 g;
    u8 b;
    u8 a;

    if (((ColorBlendWork *)work)->frame == 0) {
        ((ColorBlendWork *)work)->start = *(BlendColor *)kwlnGetColorRgb();
    }
    if (((ColorBlendWork *)work)->frame < ((ColorBlendWork *)work)->frames) {
        t = (f32)((ColorBlendWork *)work)->frame / (f32)((ColorBlendWork *)work)->frames;
        inv = 1.0f - t;
        r = btlMainBlendChannel(((ColorBlendWork *)work)->start.r, ((ColorBlendWork *)work)->target.r, t, inv);
        g = btlMainBlendChannel(((ColorBlendWork *)work)->start.g, ((ColorBlendWork *)work)->target.g, t, inv);
        b = btlMainBlendChannel(((ColorBlendWork *)work)->start.b, ((ColorBlendWork *)work)->target.b, t, inv);
        a = btlMainBlendChannel(((ColorBlendWork *)work)->start.a, ((ColorBlendWork *)work)->target.a, t, inv);
        kwlnSetColorRgba(r, g, b, a);
    } else {
        kwlnSetColorRgba(((ColorBlendWork *)work)->target.r, ((ColorBlendWork *)work)->target.g,
                         ((ColorBlendWork *)work)->target.b, ((ColorBlendWork *)work)->target.a);
        return 1;
    }
    ((ColorBlendWork *)work)->frame++;
    return 0;
}

/* Create a packed window-color blend packet with its frame duration and four target channels. */
// FUN_001BA530
u8 *btlColorBlendPacketCreate(s32 targetColor, s32 duration) {
    u8 *packet = btlPacketAlloc(0x608, 0x10);
    u8 *work;

    MEMBER(BtlPacketFunc, packet, BtlPacket, updateFunc) = btlColorBlendPacketUpdate;
    work = (u8 *)((BtlPacket *)packet)->workData;
    ((ColorBlendWork *)work)->targetPacked = targetColor;
    *(s32 *)&((ColorBlendWork *)work)->frames = duration;
    return packet;
}

/* Capture the initial scene quaternion, then publish the target rotation matrix when its duration
 * ends. */
// FUN_001BA590
u32 btlQuatMatrixPacketUpdate(void *work)
{
    typedef struct {
        f32 x;
        f32 y;
        f32 z;
    } Ba590Vec3;
    typedef struct {
        Ba590Vec3 right;
        u32 flags;
        Ba590Vec3 up;
        u32 pad1;
        Ba590Vec3 at;
        u32 pad2;
        Ba590Vec3 pos;
        u32 pad3;
    } Ba590Matrix;
    Ba590Matrix matrix;
    f32 normalization;
    f32 scaledZ;
    f32 productXW;
    f32 quatZ;
    f32 quatX;
    f32 scaledY;
    f32 scaledX;
    f32 productXY;
    f32 quatW;
    f32 productZX;
    f32 quatY;
    f32 productYZ;
    f32 productZZ;
    f32 productYY;
    f32 productXX;
    f32 productZW;
    f32 productYW;
    u32 currentFrame;
    u8 *destination;

    if (MEMBER(s32, (u8 *)work, BtlQuatMatrixWork, currentFrame) == 0) { destination = (u8 *)iGpffffb3ac;
    quatW = ((BtlBattleState *)destination)->list4.rotation.imag.x;
    scaledX = ((BtlBattleState *)destination)->list4.rotation.imag.y;
    scaledY = ((BtlBattleState *)destination)->list4.rotation.imag.z;
    normalization = ((BtlBattleState *)destination)->list4.rotation.real;
    ((BtlQuatMatrixWork *)work)->initialX = quatW;
    ((BtlQuatMatrixWork *)work)->initialY = scaledX;
    ((BtlQuatMatrixWork *)work)->initialZ = scaledY;
    ((BtlQuatMatrixWork *)work)->initialW = normalization; }
    currentFrame = ((BtlQuatMatrixWork *)work)->currentFrame;
    if (currentFrame >= ((BtlQuatMatrixWork *)work)->totalFrames) {
    quatY = ((BtlQuatMatrixWork *)work)->rotationY;
    quatX = ((BtlQuatMatrixWork *)work)->rotationX;
    quatZ = ((BtlQuatMatrixWork *)work)->rotationZ;
    quatW = ((BtlQuatMatrixWork *)work)->rotationW;
    normalization =
        2.0f / ((quatX * quatX) +
                (quatY * quatY) +
                (quatZ * quatZ) +
                (quatW * quatW));
    scaledX = quatX * normalization;
    scaledY = quatY * normalization;
    scaledZ = quatZ * normalization;
    productXW = scaledX * quatW;
    productYW = scaledY * quatW;
    productZW = scaledZ * quatW;
    productXX = quatX * scaledX;
    productYY = quatY * scaledY;
    productZZ = quatZ * scaledZ;
    productYZ = quatY * scaledZ;
    productZX = quatZ * scaledX;
    productXY = quatX * scaledY;
    matrix.right.x = 1.0f - (productYY + productZZ);
    matrix.right.y = productXY + productZW;
    matrix.right.z = productZX - productYW;
    matrix.up.x = productXY - productZW;
    matrix.up.y = 1.0f - (productZZ + productXX);
    matrix.up.z = productYZ + productXW;
    matrix.at.x = productZX + productYW;
    matrix.at.y = productYZ - productXW;
    matrix.at.z = 1.0f - (productXX + productYY);
    matrix.pos.x = 0.0f;
    matrix.pos.y = 0.0f;
    matrix.pos.z = 0.0f;
    matrix.flags = 3;
    destination = SceneDraw_GetList4Matrix();
    *(Ba590Matrix *)destination = matrix;
    return 1;
    }
    MEMBER(s32, (u8 *)work, BtlQuatMatrixWork, currentFrame) = currentFrame + 1;
    return 0;
}

/* Create the quaternion-to-matrix packet with four target components and a frame duration. */
// FUN_001BA710
u8 *btlQuatMatrixPacketCreate(f32 *rotation, s32 duration) {
    struct F4 {
        f32 x0;
        f32 x1;
        f32 x2;
        f32 x3;
    } value;
    u8 *packet = btlPacketAlloc(0x60A, 0x28);
    f32 *work;

    MEMBER(BtlPacketFunc, packet, BtlPacket, updateFunc) = btlQuatMatrixPacketUpdate;
    work = (f32 *)((BtlPacket *)packet)->workData;
    value = *(struct F4 *)rotation;
    *(struct F4 *)work = value;
    *(s32 *)&((BtlQuatMatrixWork *)work)->totalFrames = duration;
    return packet;
}

