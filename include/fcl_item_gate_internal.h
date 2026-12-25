#ifndef FCL_ITEM_GATE_INTERNAL_H
#define FCL_ITEM_GATE_INTERNAL_H

#include "type.h"

/* Each item table gate is an unsigned packed descriptor: bits 8..19
 * select the moon phase key, the low byte is its second gate argument. The shop callers retain signed
 * masked phase-key shifts: changing them to unsigned shifts changed the
 * matching EE instructions even though the mask clears the sign bit. */
u32 datItemMoonGateFirst(s16 itemId);
u32 datItemMoonGateSecond(s16 itemId);

#endif
