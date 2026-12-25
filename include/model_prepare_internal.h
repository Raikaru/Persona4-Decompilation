#ifndef MODEL_PREPARE_INTERNAL_H
#define MODEL_PREPARE_INTERNAL_H

#include "type.h"

/* mdlManager.c: the allocated model is passed through its preparation steps;
 * returns zero while a step is still pending. */
s32 mdlPrepareModel(u8 *model);

#endif
