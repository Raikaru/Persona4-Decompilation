#ifndef H_CDVD_INTERNAL_H
#define H_CDVD_INTERNAL_H

#include "Utils.h"
#include "h_cdvd.h"
#include "h_cdvd_device_internal.h"

typedef void* ADXF;

typedef struct HCdvd
{
    struct HCdvd* prev;
    struct HCdvd* next;
    u32 hasExternalMemory;
    u32 readState;
    char path[256];
    void* fileMemory;
    void* unalignedFileMemory;
    u32 fileSize;
    u8 unk_11c[8];
    u32 readByteSize;
    u8 unk_128[0x28];
    u32 fileMode;
    ADXF adxf;
    char fileName[256];
    char dir[256];
    s16 archiveFileCount;
    s16 refCount;
    s16 pendingDestroyCount;
    s16 readPollCount;
    u8 unk_360[4];
} HCdvd;

typedef struct HCdvdCache
{
    u32 isValid;
    void* requestData;
    char path[128];
    void* fileMemory;
    u32 fileSize;
    u32 unk_90;
} HCdvdCache;

extern const char D_007117a0[];
extern HCdvdCache D_008c8780[];
extern u32 D_008873ec[];
#define HCDVD_FREE(memory) (*(void (**)(void*))D_008873ec)(memory)

extern void func_004244c8(const char* message, ...);
extern s32 func_00440b68(const char* message, ...);
extern s32 strcmp(const char* left, const char* right);
extern void H_Cdvd_UpdateRequests(void);
extern void H_Cdvd_BuildPathUppercase(const char* src, char* dst);
extern void H_Cdvd_SplitPath(const char* path, char* fileNameDst, char* dirDst);
extern void H_Cdvd_NormalizePath(const char* src, char* dst);
extern void H_Cdvd_SelectDirectory(const char* dir);
extern ADXF func_004c85a0(const char* path, s32 mode);
extern void func_004c8a60(ADXF adxf);
extern void func_004d6f78(void* stream, const char* fileName);
extern void* func_004d9020(void *handle);
extern void func_0050c008(void* handle, const char* fileName);
extern void mwPlyStartFnameLp(void* mwply, const char* fname);

#endif
