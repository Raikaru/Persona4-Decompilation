#ifndef BTL_ENTRY_LIST_FLUSH_INTERNAL_H
#define BTL_ENTRY_LIST_FLUSH_INTERNAL_H

#include "type.h"

/* Free each damage entry and clear the list head slot. */
void btlEntryListFlush(u8 ** head);

#endif
