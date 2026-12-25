#ifndef BTL_UNIT_REST_MOTION_INTERNAL_H
#define BTL_UNIT_REST_MOTION_INTERNAL_H

#include "type.h"

struct BtlUnit;
/* Test whether the unit plays its configured rest motion. */
u32 btlUnitIsAtRestMotion(struct BtlUnit * unit);

#endif
