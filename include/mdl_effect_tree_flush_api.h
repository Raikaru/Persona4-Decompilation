#ifndef MDL_EFFECT_TREE_FLUSH_API_H
#define MDL_EFFECT_TREE_FLUSH_API_H

#include "type.h"

/* Flushes eligible children of an effect root for the previous frame. */
void mdlEffectFlushTreeFrame(u8 *effect);

#endif
