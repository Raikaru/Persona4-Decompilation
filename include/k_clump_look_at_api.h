#ifndef K_CLUMP_LOOK_AT_API_H
#define K_CLUMP_LOOK_AT_API_H

#include "type.h"

/* Sets the frame position and points its normalized basis toward target.
 * A null reference-up vector selects the owner's default. */
void K_ClumpLookAtBasis(u8 *object, u8 *position, u8 *target, f32 *referenceUp);

#endif
