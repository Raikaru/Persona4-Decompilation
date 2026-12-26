#ifndef CMM_ELIGIBLE_COMMUNITY_API_H
#define CMM_ELIGIBLE_COMMUNITY_API_H

#include "type.h"

/* Returns the selected community ID promoted from its stored u16,
 * or zero when no entry qualifies. The script consumes a full word. */
s32 cmmNthEligibleCommunity(s32 requestedIndex, s32 month, s32 day);

#endif
