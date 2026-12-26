#ifndef RW_ERROR_OWNER_INTERNAL_H
#define RW_ERROR_OWNER_INTERNAL_H
#include "type.h"
/* Same two signed words as RenderWare's RwError in baerr.h. */
struct RwError {
    s32 pluginID;
    s32 errorCode;
};
s32 func_003df590(s64 code, ...);
struct RwError *func_003df4d0(struct RwError *code);
#endif
