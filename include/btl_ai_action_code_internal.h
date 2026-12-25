#ifndef BTL_AI_ACTION_CODE_INTERNAL_H
#define BTL_AI_ACTION_CODE_INTERNAL_H

#include "type.h"

struct BtlAction;
struct BtlAiCommandWork;
/* Decode the action selector into command-work kind, skill and plan. */
void btlAICommandSetActionCode(struct BtlAction * action, struct BtlAiCommandWork * work, u16 actionCode);

#endif
