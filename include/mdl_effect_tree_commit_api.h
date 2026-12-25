#ifndef MDL_EFFECT_TREE_COMMIT_API_H
#define MDL_EFFECT_TREE_COMMIT_API_H

#include "type.h"

/* Commit the root's current frame and propagate eligible child state. */
void mdlEffectCommitTreeFrame(u8 *effect);

#endif
