#ifndef DAT_CALC_MAX_HP_INTERNAL_H
#define DAT_CALC_MAX_HP_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Maximum HP calculation returns an unsigned halfword. */
u16 datCalcMaxHp(struct DatUnit *unit);

#endif
