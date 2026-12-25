#ifndef FIELD_RESOURCE_SUPPORT_API_H
#define FIELD_RESOURCE_SUPPORT_API_H
#include "type.h"

struct Model;
s32 KMisc_CreateDelayMdlFree(struct Model *mdl, s32 countdown);
u32 K_Clump_GeometryHasMatUsrData(void *geometry, const char *name);
void hMaestroFreeListSet(u8 *listSet);

#endif
