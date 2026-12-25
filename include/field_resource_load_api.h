#ifndef FIELD_RESOURCE_LOAD_API_H
#define FIELD_RESOURCE_LOAD_API_H
#include "type.h"

/* Field resource construction and asynchronous load phases. */
u8 *FldResource_Create(char *path);
s32 FldResource_IsFileLoaded(u8 *resource);
void FldResource_ParseChunks(u8 *resource);
s32 FldResource_PollLoads(u8 *resource);

#endif
