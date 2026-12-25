#ifndef RW_GAME_DEVICE_SLOT_INTERNAL_H
#define RW_GAME_DEVICE_SLOT_INTERNAL_H

#include "rw_game_device_internal.h"

/* Absolute aliases of observed P4 device members. Keep each original
 * array-shaped symbol independent; using the common rwGlobals base
 * changes CodeWarrior's load scheduling in the primitive draw paths. */
extern RwRenderStateSetFunc D_00887300[];
extern RwRenderStateGetFunc D_00887304[];
extern RwIm2DRenderPrimitiveFunction D_00887310[];
#define rwGameDeviceSetState D_00887300[0]
#define rwGameDeviceGetState D_00887304[0]
#define rwGameDeviceRenderPrimitive D_00887310[0]

/* The six primitive state rows are two words each in retail; primitive.c's
 * sRenderStates supplies the enum/word interpretation. RenderStateSet takes
 * the second word through its pointer-valued ABI, including scalar states. */
typedef union P4PrimitiveRenderStateValue {
    u32 word;
    void *pointer;
} P4PrimitiveRenderStateValue;

typedef struct P4PrimitiveRenderState {
    RwRenderState state;
    P4PrimitiveRenderStateValue value;
} P4PrimitiveRenderState;

typedef char P4PrimitiveRenderStateValueSizeCheck[sizeof(P4PrimitiveRenderStateValue) == 4 ? 1 : -1];
typedef char P4PrimitiveRenderStateSizeCheck[sizeof(P4PrimitiveRenderState) == 8 ? 1 : -1];
extern P4PrimitiveRenderState D_00712490[6];

#endif
