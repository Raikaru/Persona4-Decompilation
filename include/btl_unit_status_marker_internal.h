#ifndef BTL_UNIT_STATUS_MARKER_INTERNAL_H
#define BTL_UNIT_STATUS_MARKER_INTERNAL_H

#include "type.h"

struct BtlUnit;
struct RwV3d;
/* Return the three-float status-marker position. */
void btlUnitGetStatusMarkerPoint(struct BtlUnit * unit, struct RwV3d * outPosition);

#endif
