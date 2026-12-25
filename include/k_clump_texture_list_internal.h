#ifndef K_CLUMP_TEXTURE_LIST_INTERNAL_H
#define K_CLUMP_TEXTURE_LIST_INTERNAL_H

#include "type.h"

/* Release the texture names and their linked entries (k_clump.c). */
void K_Clump_FreeTextureNameList(u32 *listHead);

#endif
