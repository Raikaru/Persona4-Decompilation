#ifndef SEQUENCE_REQUEST_INTERNAL_H
#define SEQUENCE_REQUEST_INTERNAL_H

#include "type.h"

/* Request a sequence change. A non-null parameters pointer names the
 * payload copied for a delayed transition or passed to the immediate start
 * callback; parameterSize is the delayed payload byte count. */
void sequenceRequest(s32 sequenceId, void *parameters, s32 parameterSize, s32 delay);

#endif
