#ifndef BTL_UNIT_SAVE_RESET_API_H
#define BTL_UNIT_SAVE_RESET_API_H

#include "type.h"

/* Reset the ten 0x14-byte saved unit-record slots supplied by g_data. */
void btlUnitRecordResetSaveTable(u8 *context);

#endif
