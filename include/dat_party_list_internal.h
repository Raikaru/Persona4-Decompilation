#ifndef DAT_PARTY_LIST_INTERNAL_H
#define DAT_PARTY_LIST_INTERNAL_H

#include "type.h"

/* Party roster IDs are emitted as signed halfwords, not opaque byte rows. */
s16 datBuildPartyIdList(s16 *ids);
s16 datBuildMemberIdListExcluding5(s16 *ids);

#endif
