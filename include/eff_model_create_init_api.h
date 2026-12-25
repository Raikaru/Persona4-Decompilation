#ifndef EFF_MODEL_CREATE_INIT_API_H
#define EFF_MODEL_CREATE_INIT_API_H

#include "type.h"

/* Get/create a model effect instance or initialize its prepared model. */
void *EffModelFindOrCreate(void *effect);
void EffModelInit(u8 *model);

#endif
