#ifndef CMM_NAME_RECORD_INTERNAL_H
#define CMM_NAME_RECORD_INTERNAL_H

#include "type.h"

/* Returns the actual 64-byte name record for the supplied ID word. */
u8 *cmmNameRecord(u32 nameId);
u8 *cmmSlotNameRecord(u32 slotId);

#endif
