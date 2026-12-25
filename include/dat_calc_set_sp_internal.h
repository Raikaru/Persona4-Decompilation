#ifndef DAT_CALC_SET_SP_INTERNAL_H
#define DAT_CALC_SET_SP_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Store the unit SP halfword. */
void datCalcSetSp(struct DatUnit * unit, u16 sp);

#endif
