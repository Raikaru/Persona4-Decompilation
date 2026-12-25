#ifndef DAT_CALC_ENEMY_FLAG_INTERNAL_H
#define DAT_CALC_ENEMY_FLAG_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Test the extended enemy row flag 0x80. */
s32 datCalcEnemyHasExtendedFlag(struct DatUnit *unit);

#endif
