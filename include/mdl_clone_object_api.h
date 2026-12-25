#ifndef MDL_CLONE_OBJECT_API_H
#define MDL_CLONE_OBJECT_API_H

#include "type.h"

/* Allocate a copy of a model object from its byte-base address. */
u32 *mdlCloneModelObject(u8 *source);

#endif
