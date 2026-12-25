#ifndef FIELD_RESOURCE_DESTROY_INTERNAL_H
#define FIELD_RESOURCE_DESTROY_INTERNAL_H

#include "type.h"

/* Release the allocated field resource object and its owned entries. */
void FldResource_Destroy(u8 *resource);

#endif
