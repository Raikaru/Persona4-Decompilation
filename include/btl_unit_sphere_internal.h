#ifndef BTL_UNIT_SPHERE_INTERNAL_H
#define BTL_UNIT_SPHERE_INTERNAL_H

struct BtlUnit;
struct RwV3d;
/* Transform the local sphere center into the caller's three-float world vector. */
void btlUnitGetSphereWorldCenter(struct BtlUnit *unit, struct RwV3d *dst);

#endif
