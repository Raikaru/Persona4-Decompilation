#ifndef RW_MATRIX_OPTIMIZE_INTERNAL_H
#define RW_MATRIX_OPTIMIZE_INTERNAL_H

#include "rw_types_internal.h"

/* RenderWare bamatrix.h tolerance layout, without the SDK camera types. */
typedef struct RwMatrixTolerance {
    RwReal Normal;
    RwReal Orthogonal;
    RwReal Identity;
} RwMatrixTolerance;

struct RwMatrixTag;
extern s32 RwEngineGetMatrixTolerances(RwMatrixTolerance *tolerance);
extern struct RwMatrixTag *RwMatrixOptimize(struct RwMatrixTag *matrix,
                                           const RwMatrixTolerance *tolerance);

extern struct RwMatrixTag *RwMatrixUpdate(struct RwMatrixTag *matrix);

#endif
