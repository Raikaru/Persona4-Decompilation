#ifndef MDL_EFFECT_CLONE_UNIQUE_API_H
#define MDL_EFFECT_CLONE_UNIQUE_API_H

#include "type.h"

/* Clone an effect tree or create a uniquely owned model from source bytes. */
u8 *mdlEffectClone(u8 *effect);
u8 *mdlEffectCreateUniqueModel(u8 *model, s32 size);

#endif
