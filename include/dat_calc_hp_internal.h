#ifndef DAT_CALC_HP_INTERNAL_H
#define DAT_CALC_HP_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Retail HP accessor returns the unit's unsigned stored halfword. */
u16 datCalcGetHp(struct DatUnit *unit);

#endif
