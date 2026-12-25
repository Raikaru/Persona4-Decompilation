#ifndef DAT_SAVED_PARTY_MONEY_INTERNAL_H
#define DAT_SAVED_PARTY_MONEY_INTERNAL_H

#include "type.h"

/* Saved money is a word and party slot IDs are signed halfwords. */
void datSetMoney(u32 amount);
void datSetPartyId(s32 idx, s16 pcId);

#endif
