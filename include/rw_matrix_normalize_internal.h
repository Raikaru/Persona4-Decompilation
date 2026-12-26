#ifndef RW_MATRIX_NORMALIZE_INTERNAL_H
#define RW_MATRIX_NORMALIZE_INTERNAL_H

struct RwMatrixTag;
/* Retail tail-forwarder: reads the source's 0x40-byte matrix, writes the
 * destination basis/translation and flags, returns the same destination. */
struct RwMatrixTag *func_003df9f0(struct RwMatrixTag *destination, const struct RwMatrixTag *source);
struct RwMatrixTag *func_003e0670(struct RwMatrixTag *destination, const struct RwMatrixTag *source);

#endif
