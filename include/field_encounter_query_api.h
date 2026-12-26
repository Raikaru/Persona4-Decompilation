#ifndef FIELD_ENCOUNTER_QUERY_API_H
#define FIELD_ENCOUNTER_QUERY_API_H
#include "type.h"

s32 Encount_GetEntryFlags(s32 field, s32 room, s32 entryIndex);
s32 Encount_GetEntryRate(s32 field, s32 room, s32 entryIndex);
s32 Encount_GetEntryRateOrOverride(s32 field, s32 room, s32 entryIndex);

#endif
