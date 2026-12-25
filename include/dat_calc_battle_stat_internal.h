#ifndef DAT_CALC_BATTLE_STAT_INTERNAL_H
#define DAT_CALC_BATTLE_STAT_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Read the unit battle stat byte. */
u8 datCalcGetBattleStat(struct DatUnit * unit, s32 statIndex);

#endif
