#ifndef K_CLUMP_MATERIAL_QUERY_INTERNAL_H
#define K_CLUMP_MATERIAL_QUERY_INTERNAL_H

#include "type.h"

/* Implemented by k_clump.c. Nonzero indicates a matching material property. */
u32 K_Clump_ClumpHasMatUsrData(void *clump, const char *name);

#endif
