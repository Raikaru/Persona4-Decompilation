#ifndef BTL_ACTION_STATE_API_H
#define BTL_ACTION_STATE_API_H

#include "type.h"

struct BtlAction;
/* Set the action state. */
void btlActionSetState(struct BtlAction * action, u16 state);

#endif
