#ifndef CMM_TABLE_HEAD_INTERNAL_H
#define CMM_TABLE_HEAD_INTERNAL_H

#include "type.h"

/* Sets the community table head from a saved unsigned halfword ID. */
void cmmCommunitySetTableHead(u16 value);
u16 cmmCommunityGetTableHead(void);

#endif
