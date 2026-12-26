#ifndef FIELD_CLUMP_VECTOR_API_H
#define FIELD_CLUMP_VECTOR_API_H

/* Applies the material-property vector to the object or its clump atomics. */
void FldRc_SetClumpVector(void *object, void *scale);
void FldRc_SetObjectVector(void *object, void *scale);
#endif
