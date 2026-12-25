#ifndef AF_PACK_OWNER_INTERNAL_H
#define AF_PACK_OWNER_INTERNAL_H
#include "type.h"

/* Release the entries owned by this guest handle. */
void AfPackReleaseByOwner(s32 owner);

#endif
