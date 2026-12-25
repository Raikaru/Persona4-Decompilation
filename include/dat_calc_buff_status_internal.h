#ifndef DAT_CALC_BUFF_STATUS_INTERNAL_H
#define DAT_CALC_BUFF_STATUS_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Signed packed buff level or high-index flag bit. */
s8 datCalcGetBuffStatus(struct DatUnit * unit, s32 buffIndex);

#endif
