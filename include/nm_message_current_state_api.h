#ifndef NM_MESSAGE_CURRENT_STATE_API_H
#define NM_MESSAGE_CURRENT_STATE_API_H

#include "type.h"

/* Current-record state and the guest address used for initialization. */
u32 nmMesWindowCurrentAnim(void);
void nmMesWindowSetCurrentFlag(u8 cursor);
void nmMesWindowInitRecord(s32 recordAddress);

#endif
