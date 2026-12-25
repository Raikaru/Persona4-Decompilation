#ifndef BTL_FORMATION_ENTRY_ALLOC_INTERNAL_H
#define BTL_FORMATION_ENTRY_ALLOC_INTERNAL_H

#include "type.h"

struct BtlAttachWork;
struct BtlFormationState;
struct BtlUnit;
/* Allocate attach work plus one handle per selected formation resource entry. */
struct BtlAttachWork * btlFormationAllocEntry(struct BtlFormationState * table, s32 tableIndex, struct BtlUnit * unit, struct BtlUnit * target, s32 flags);

#endif
