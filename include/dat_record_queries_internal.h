#ifndef DAT_RECORD_QUERIES_INTERNAL_H
#define DAT_RECORD_QUERIES_INTERNAL_H

#include "type.h"

/* Saved party/equipment IDs are signed halfwords. Persona level is a byte
 * read through the legacy guest-address word at this API boundary. */
s16 datGetPartyId(s32 idx);
s16 datGetEquippedItemByUnit(s16 unitId, s16 slotIndex);
u8 datPersonaGetLevel(s32 persona);

#endif
