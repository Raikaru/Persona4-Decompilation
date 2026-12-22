#ifndef NMLIST_DEFAULT_CALLBACKS_INTERNAL_H
#define NMLIST_DEFAULT_CALLBACKS_INTERNAL_H

#include "type.h"

/* Default manager callback symbols return zero without additional work. */
s32 comuDataInsertNoop(void);
s32 comuDataRemoveNoop(void);
s32 comuDataUpdateNoop(void);

#endif
