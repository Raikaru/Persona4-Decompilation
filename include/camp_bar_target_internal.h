#ifndef CAMP_BAR_TARGET_INTERNAL_H
#define CAMP_BAR_TARGET_INTERNAL_H

#include "type.h"
#include "member_access.h"

/* Config and Radar graph bars share the ten-byte timed target record
 * consumed by datSmoothTargetStep. */
typedef struct RadarBarTarget {
    s16 target, bound, countdown, current, stepCountdown;
} RadarBarTarget;

typedef char RadarBarTargetSizeCheck[sizeof(RadarBarTarget) == 0xA ? 1 : -1];
typedef char RadarBarTargetCurrentCheck[MEMBER_OFFSET(RadarBarTarget, current) == 6 ? 1 : -1];

#endif
