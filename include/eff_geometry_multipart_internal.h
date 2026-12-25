#ifndef EFF_GEOMETRY_MULTIPART_INTERNAL_H
#define EFF_GEOMETRY_MULTIPART_INTERNAL_H

#include "eff_geometry_block_internal.h"

/* GeometryCreateMultiPart allocates the 0x58-byte header followed by one
 * material pointer per part. The constructor sets all count halfwords;
 * consumers retain the original signed or unsigned interpretation. */
typedef struct EffGeometryMultiPart {
    EffGeometryBlock base;
    union {
        struct { s16 signedValue; s16 totalVertices; };
        u16 value;
        s16 signedHalf[2];
    } partCount; /* +0x48 */
    union {
        s16 signedHalf[2];
        u8 byte[4];
    } totalTriangles; /* +0x4C */
    union {
        u8 byte[4];
    } unk50;
    union {
        u8 *materials;
        s32 materialAddress;
    }; /* +0x54 */
} EffGeometryMultiPart;

typedef char EffGeometryMultiPartSizeCheck[(sizeof(EffGeometryMultiPart) == 0x58) ? 1 : -1];

#endif
