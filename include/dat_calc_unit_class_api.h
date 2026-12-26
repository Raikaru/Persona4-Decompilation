#ifndef DAT_CALC_UNIT_CLASS_API_H
#define DAT_CALC_UNIT_CLASS_API_H
#include "type.h"
struct DatUnit;
/* Script hands off a signed halfword; only the low tactic byte is stored. */
void datCalcSetUnitClass(struct DatUnit *unit, s16 tactic);
#endif
