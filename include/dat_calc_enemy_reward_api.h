#ifndef DAT_CALC_ENEMY_REWARD_API_H
#define DAT_CALC_ENEMY_REWARD_API_H
#include "type.h"
struct DatUnit;
/* Enemy reward table halfwords are zero-extended and consumed as words. */
s32 datCalcEnemyExp(struct DatUnit *unit);
#endif
