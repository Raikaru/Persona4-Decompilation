#ifndef DAT_CALC_CLEAR_BUFF_LEVEL_INTERNAL_H
#define DAT_CALC_CLEAR_BUFF_LEVEL_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Clear one packed buff level and its flag bit. */
void datCalcClearBuffLevel(struct DatUnit *unit, s32 buffIndex);

#endif
