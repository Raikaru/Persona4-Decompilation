#ifndef CMM_PROFILE_RECORDS_H
#define CMM_PROFILE_RECORDS_H

#include "type.h"
#include "member_access.h"

/* Chunk 26 has 72-byte profiles: four weather rows followed by four
 * attribute records; chunk 27 contains six 14-byte fishing rows. */
typedef struct CmmWeatherRow { s8 weight[6]; } CmmWeatherRow;
typedef struct CmmMonthAttribute {
    u16 first, second;
    s32 third, fourth;
} CmmMonthAttribute;
typedef struct CmmMonthProfile {
    CmmWeatherRow weather[4];
    CmmMonthAttribute attributes[4];
} CmmMonthProfile;
typedef struct CmmFishingRecord {
    s16 base, span, biteFrames, effect, targetProgress, decayFrames, roundFrames;
} CmmFishingRecord;

typedef char CmmMonthProfileSizeCheck[sizeof(CmmMonthProfile) == 0x48 ? 1 : -1];
typedef char CmmMonthProfileAttributesCheck[MEMBER_OFFSET(CmmMonthProfile, attributes) == 0x18 ? 1 : -1];
typedef char CmmFishingRecordSizeCheck[sizeof(CmmFishingRecord) == 0xE ? 1 : -1];
typedef char CmmFishingRecordEffectCheck[MEMBER_OFFSET(CmmFishingRecord, effect) == 6 ? 1 : -1];

#endif
