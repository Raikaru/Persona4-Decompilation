#ifndef CAMP_COMMUNITY_STEP_INTERNAL_H
#define CAMP_COMMUNITY_STEP_INTERNAL_H

#include "type.h"

/* Camp/community entry and transition steps operate on their byte work blocks; menu phase is a word. */
void datSmoothTargetStep(u8 *transition);
void datCommunityEntryStep(u8 *communityEntry);
s32 datCommunityMenuStep(u32 *phase, s32 *active, u8 *listWork);

#endif
