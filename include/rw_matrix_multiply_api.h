#ifndef RW_MATRIX_MULTIPLY_API_H
#define RW_MATRIX_MULTIPLY_API_H

/* RenderWare PS2 sky2 matrix multiply: writes the destination, reads two
 * matrices, and returns the destination. Local 0x40 matrix views may cross
 * this ABI as explicit pointers to complete matrices. */
struct RwMatrixTag;
struct RwMatrixTag *RwMatrixMultiply(struct RwMatrixTag *destination,
                                     const struct RwMatrixTag *first,
                                     const struct RwMatrixTag *second);

#endif
