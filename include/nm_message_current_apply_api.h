#ifndef NM_MESSAGE_CURRENT_APPLY_API_H
#define NM_MESSAGE_CURRENT_APPLY_API_H

#include "type.h"

/* Drive the current message record through its measured signed record-index contract. */
s32 nmMesWindowShowCurrentRecord(s32 recordIndex);
s32 nmMesWindowSetCurrentParam(s32 recordIndex);

#endif
