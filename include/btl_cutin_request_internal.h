#ifndef BTL_CUTIN_REQUEST_INTERNAL_H
#define BTL_CUTIN_REQUEST_INTERNAL_H

#include "type.h"
#include "member_access.h"

/* Both 0xC00 and 0xC04 packet creators copy the same ten-byte request.
 * The all-out cut-in consumes the count and all three signed IDs; the
 * single-resource cut-ins consume only the first signed ID. Producers
 * retain the original unsigned character-ID halfword transport. */
typedef struct BtlCutinRequest {
    u16 kind;
    union { s16 ids[3]; u16 rawIds[3]; };
    s16 count;
} BtlCutinRequest;

typedef char BtlCutinRequestSizeCheck[(sizeof(BtlCutinRequest) == 0xA) ? 1 : -1];
typedef char BtlCutinRequestIdsCheck[(MEMBER_OFFSET(BtlCutinRequest, ids) == 2) ? 1 : -1];
typedef char BtlCutinRequestRawIdsCheck[(MEMBER_OFFSET(BtlCutinRequest, rawIds) == 2) ? 1 : -1];
typedef char BtlCutinRequestCountCheck[(MEMBER_OFFSET(BtlCutinRequest, count) == 8) ? 1 : -1];

/* Some callers pass a larger stack buffer or initialize only the fields
 * used for their kind; preserve the byte-buffer entry points. */
u8 *btlCutinCreatePacket(u8 *request);
u8 *btlSoundLoadPacketNew(const void *request);
/* Dispatcher passes the owned request to both lifecycle hooks. */
void btlCutinLoad(void *work);
void btlCutinSetupName(void *work);

#endif
