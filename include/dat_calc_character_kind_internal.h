#ifndef DAT_CALC_CHARACTER_KIND_INTERNAL_H
#define DAT_CALC_CHARACTER_KIND_INTERNAL_H

#include "type.h"

struct DatUnit;
/* Read the party-character table kind byte. */
u8 datCalcGetCharacterTableKind(struct DatUnit * unit);

#endif
