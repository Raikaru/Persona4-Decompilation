#ifndef BTL_ACTION_UNIT_API_H
#define BTL_ACTION_UNIT_API_H

#include "type.h"

struct BtlAction;
struct BtlUnit;
/* Attach the battle unit and mark action unit ownership. */
void btlActionSetUnit(struct BtlAction * action, struct BtlUnit * unit);

#endif
