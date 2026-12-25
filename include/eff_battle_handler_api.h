#ifndef EFF_BATTLE_HANDLER_API_H
#define EFF_BATTLE_HANDLER_API_H

#include "type.h"

/* The owner stores this availability callback beside the handler table. */
typedef s32 (*EffBattleGate)(void);
void EffBattleSetHandlerTable(u8 *handlers, EffBattleGate context);

#endif
