#ifndef BTL_UNIT_SIDE_FIND_INTERNAL_H
#define BTL_UNIT_SIDE_FIND_INTERNAL_H

#include "type.h"

struct BtlUnit;
/* Find a unit with the character id in the specified genus list. */
struct BtlUnit * btlUnitFindInSideById(s32 genus, s32 characterId);

#endif
