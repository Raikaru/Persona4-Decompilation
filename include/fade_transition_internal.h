#ifndef FADE_TRANSITION_INTERNAL_H
#define FADE_TRANSITION_INTERNAL_H

#include "type.h"

/* Implemented in fade.c. The result is 1 for an accepted transition
 * request, or 0 when the controller/state cannot accept it. */
s32 fadeBeginTransition(s32 mode, s32 duration);
s32 fadeBeginReturnTransition(s32 mode, s32 duration);

#endif
