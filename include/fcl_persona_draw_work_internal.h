#ifndef FCL_PERSONA_DRAW_WORK_INTERNAL_H
#define FCL_PERSONA_DRAW_WORK_INTERNAL_H

#include "type.h"

/* The persona display task allocates 0x14 bytes in fclDrawTaskCreate,
 * and fclDrawTaskStep uses the same state, child and mode/kind. The
 * child is a task pointer; its address is converted to a signed/unsigned
 * guest word only at APIs that still use those argument representations. */
typedef struct FclPersonaDrawWork {
    s8 state;
    u8 pad01[3];
    u8 *personaTask;
    u32 mode;
    s8 kind;
    s8 flag;
    u8 pad0E[2];
    s32 extraValue;
} FclPersonaDrawWork;

typedef char FclPersonaDrawWorkSizeCheck[(sizeof(FclPersonaDrawWork) == 0x14) ? 1 : -1];

#endif
