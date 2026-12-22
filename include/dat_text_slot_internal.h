#ifndef DAT_TEXT_SLOT_INTERNAL_H
#define DAT_TEXT_SLOT_INTERNAL_H
#include "type.h"
#include "member_access.h"

struct RwTexture;

/* datTextSlotLoadStep creates the texture from a filer request. The wipe,
 * community portrait/label and shuffle face embed this same 0x110-byte slot.
 * Integer handles retain the original guest-word storage. */
typedef struct DatTextSlot {
    s32 state;
    s32 resource;
    union { s32 handle; u8 *node; } request;
    union { s32 handle; struct RwTexture *texture; } result;
    u8 path[0x100];
} DatTextSlot;

typedef char DatTextSlotSizeCheck[(sizeof(DatTextSlot) == 0x110) ? 1 : -1];
typedef char DatTextSlotResourceCheck[(MEMBER_OFFSET(DatTextSlot, resource) == 4) ? 1 : -1];
typedef char DatTextSlotRequestCheck[(MEMBER_OFFSET(DatTextSlot, request) == 8) ? 1 : -1];
typedef char DatTextSlotResultCheck[(MEMBER_OFFSET(DatTextSlot, result) == 0xC) ? 1 : -1];
typedef char DatTextSlotPathCheck[(MEMBER_OFFSET(DatTextSlot, path) == 0x10) ? 1 : -1];

void datTextSlotSetString(s32 *slotWords, u8 *text);
s32 datTextSlotLoadStep(u8 *slot);
void datTextSlotRelease(u8 *slot);
#endif
