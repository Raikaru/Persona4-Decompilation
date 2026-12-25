#ifndef FCL_SHOP_READY_API_H
#define FCL_SHOP_READY_API_H

#include "type.h"

/* Shop readiness and mode operate on the actual task handle. */
s32 fclShopDrawIsReady(void *task);
void fclShopDrawSetMode(void *task, s8 state);

#endif
