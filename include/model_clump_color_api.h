#ifndef MODEL_CLUMP_COLOR_API_H
#define MODEL_CLUMP_COLOR_API_H

#include "type.h"

/* Return model-owned clump and four-byte packed color storage. */
void *mdlGetClump(void *model);
void *mdlGetColor(void *model);

#endif
