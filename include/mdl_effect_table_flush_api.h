#ifndef MDL_EFFECT_TABLE_FLUSH_API_H
#define MDL_EFFECT_TABLE_FLUSH_API_H

#include "type.h"

/* Optionally select the effect table and process the root's child frames. */
void mdlEffectFlushWithTable(void *table, void *effect);
void mdlEffectAdvanceAndFlushWithTable(void *table, void *effect);

#endif
