#ifndef BTL_FORMATION_ATTACH_LIFETIME_INTERNAL_H
#define BTL_FORMATION_ATTACH_LIFETIME_INTERNAL_H
#include "btl_formation_attach_internal.h"
#include "member_access.h"

/* btlFormationAllocEntry allocates the 0x68-byte attachment work, then
 * count handle words immediately after the prefix. The destructor consumes
 * that same count and handle table; it does not own a separate P3-style
 * work record ending at 0x5C. */
typedef char BtlAttachLifetimeSizeCheck[(sizeof(BtlAttachWork) == 0x68) ? 1 : -1];
typedef char BtlAttachLifetimeCountCheck[(MEMBER_OFFSET(BtlAttachWork, count) == 0x54) ? 1 : -1];
typedef char BtlAttachLifetimeHandlesCheck[(MEMBER_OFFSET(BtlAttachWork, handles) == 0x58) ? 1 : -1];
typedef char BtlAttachLifetimeCachedPositionCheck[(MEMBER_OFFSET(BtlAttachWork, cachedPosition) == 0x5C) ? 1 : -1];
void btlFormationResetState(BtlAttachWork *work);
#endif
