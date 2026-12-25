#ifndef MDL_ATTACHED_OWNER_API_H
#define MDL_ATTACHED_OWNER_API_H

#include "type.h"

/* Writes the owner pointer on a model and each enabled attached-slot model. */
void mdlSetAttachedOwner(void *model, void *owner);

#endif
