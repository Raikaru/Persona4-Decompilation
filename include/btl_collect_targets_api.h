#ifndef BTL_COLLECT_TARGETS_API_H
#define BTL_COLLECT_TARGETS_API_H
#include "type.h"
/* The owner consumes full argument words and masks its side/filter selectors to bytes. */
void btlEffectCollectTargetUnits(u8 *action, u8 *selection, u32 sideFlags, u32 filterFlags, u32 statusMask);
#endif
