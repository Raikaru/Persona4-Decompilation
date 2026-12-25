#ifndef FIELD_LOADER_IO_API_H
#define FIELD_LOADER_IO_API_H
#include "type.h"

void *H_Calloc(u32 count, size_t size);
void H_Cdvd_StartPlayback(void *handle, const char *path, s32 synchronous);
u8 *sdkFilerTaskCreate(void *parent, const char *path);
s32 sdkFilerPollResult(u8 *task, s8 *resultPath);

#endif
