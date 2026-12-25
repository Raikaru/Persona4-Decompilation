#ifndef KWLN_CAMERA_QUERY_INTERNAL_H
#define KWLN_CAMERA_QUERY_INTERNAL_H

#include "type.h"

/* The scene rig owns a signed guest-address word (not a native pointer).
 * Each caller retains its original camera or RenderWare-object view. */
s32 kwlnGetCamera(void);

#endif
