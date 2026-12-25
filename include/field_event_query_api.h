#ifndef FIELD_EVENT_QUERY_API_H
#define FIELD_EVENT_QUERY_API_H

#include "type.h"

/* Nearby grid-resource queries return guest addresses, while the actor
 * search returns the selected actor record. */
s32 FldEvent_GetNearestEntry(void);
s32 FldEvent_GetTriggerEntry(void);
s32 *FldEvent_FindFirstRegionActor(u8 *actor, f32 distance, f32 fieldOfView);
u32 evtMainIsFlagSet(void);
struct RwV3d;
void fldBoardGetOccupiedCenter(struct RwV3d *center);

#endif
