#ifndef DAT_CALC_SP_INTERNAL_H
#define DAT_CALC_SP_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Return the stored SP halfword as a word result. */
u32 datCalcGetSp(struct DatUnit *unit);

#endif
