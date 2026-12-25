#ifndef K_CLUMP_MATERIAL_QUERY_INTERNAL_H
#define K_CLUMP_MATERIAL_QUERY_INTERNAL_H

#include "type.h"

/* Return whether the material carries the named user-data entry (k_clump.c). */
struct RpMaterial;
u32 K_Clump_MatUsrDataHasData(const struct RpMaterial *material, const char *name);

#endif
