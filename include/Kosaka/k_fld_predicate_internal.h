#ifndef K_FLD_PREDICATE_INTERNAL_H
#define K_FLD_PREDICATE_INTERNAL_H

#include "type.h"

struct RwV3d;
struct RwMatrix;

/* Implemented by k_event.c. The result is 0 or 1. */
u32 K_FldEvent_IsPosWithinFov(const struct RwMatrix *viewerMat, const struct RwV3d *targetPos, f32 fov);
u32 K_FldEvent_ArePosWithinDist(const struct RwV3d *posA, const struct RwV3d *posB, f32 maxDist);

u32 FldEvent_HasLineOfSight(const struct RwMatrix *viewerMat, const struct RwV3d *targetPos, f32 fov, f32 maxDist);

#endif
