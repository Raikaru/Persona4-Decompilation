#ifndef H_CDVD_INTERNAL_H
#define H_CDVD_INTERNAL_H

#include "Utils.h"
#include "h_cdvd.h"
#include "h_cdvd_device_internal.h"
#include "h_cdvd_cache_internal.h"
#include "h_cdvd_path_internal.h"
#include "h_cdvd_node_internal.h"

extern const char D_007117a0[];
extern HCdvdCache D_008c8780[];
extern u32 D_008873ec[];
#define HCDVD_FREE(memory) (*(void (**)(void*))D_008873ec)(memory)

extern void func_004244c8(const char* message, ...);
extern s32 func_00440b68(const char* message, ...);
extern s32 strcmp(const char* left, const char* right);
extern void H_Cdvd_UpdateRequests(void);
extern ADXF func_004c85a0(const char* path, s32 mode);
extern void func_004c8a60(ADXF adxf);
extern void func_004d6f78(void* stream, const char* fileName);
extern void* func_004d9020(void *handle);
extern void func_0050c008(void* handle, const char* fileName);
extern void mwPlyStartFnameLp(void* mwply, const char* fname);

#endif
