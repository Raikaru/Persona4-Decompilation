#ifndef RW_STREAM_RW_INTERNAL_H
#define RW_STREAM_RW_INTERNAL_H
#include "type.h"
struct RwStream;
/* Retail aliases of RwStreamFindChunk, RwStreamRead, and RwStreamWrite. */
s32 func_003df050(struct RwStream *stream, u32 type, u32 *lengthOut, u32 *versionOut);
u32 func_003e2910(struct RwStream *stream, void *buffer, u32 length);
struct RwStream *func_003e2ce0(struct RwStream *stream, u32 length);
struct RwStream *func_003e2ab0(struct RwStream *stream, const void *buffer, u32 length);
/* Stream scalar adapters in code1_003d. */
struct RwStream *func_003df240(struct RwStream *stream, const s32 *ints, u32 numBytes);
struct RwStream *func_003df270(struct RwStream *stream, const s16 *ints, u32 numBytes);
struct RwStream *func_003df2a0(struct RwStream *stream, f32 *reals, u32 numBytes);
struct RwStream *func_003df300(struct RwStream *stream, s32 *ints, u32 numBytes);
struct RwStream *func_003df360(struct RwStream *stream, s16 *ints, u32 numBytes);
#endif
