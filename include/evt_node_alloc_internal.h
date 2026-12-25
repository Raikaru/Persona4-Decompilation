#ifndef EVT_NODE_ALLOC_INTERNAL_H
#define EVT_NODE_ALLOC_INTERNAL_H

#include "type.h"

/* Allocate and insert an event node into the owner list (evtMain.c).
 * The second argument is the existing guest-address word. */
void *evtNodeAlloc(s32 kind, s32 ownerAddress);

#endif
