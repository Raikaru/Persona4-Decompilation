#ifndef CMM_RECORD_QUERY_INTERNAL_H
#define CMM_RECORD_QUERY_INTERNAL_H

#include "type.h"
#include "cmm_name_record_internal.h"

/* Community values are unsigned halfwords. */
u16 cmmCommunityRecordValue(s32 communityId);

#endif
