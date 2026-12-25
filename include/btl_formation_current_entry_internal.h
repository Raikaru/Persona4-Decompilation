#ifndef BTL_FORMATION_CURRENT_ENTRY_INTERNAL_H
#define BTL_FORMATION_CURRENT_ENTRY_INTERNAL_H

#include "type.h"

struct BtlTargetSelection;
/* Return the selected guest action address from the target selection. */
u32 btlFormationCurrentEntry(struct BtlTargetSelection * formation);

#endif
