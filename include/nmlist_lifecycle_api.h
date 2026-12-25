#ifndef NMLIST_LIFECYCLE_API_H
#define NMLIST_LIFECYCLE_API_H

#include "type.h"

/* Destroys the actual byte-addressed list-manager allocation. */
void nmListDestroyManager(u8 *manager);

/* Allocate manager/node storage and install the insertion/removal/update hooks.
 * The owner slot is the existing byte-addressed guest word. */
typedef int (*NmlistCreateCallback)();
u8 *nmListAllocManager(s32 payloadSize, NmlistCreateCallback onInsert, NmlistCreateCallback onRemove, NmlistCreateCallback onUpdate);
u8 *nmListAppendNode(u8 *manager, u8 *owner, s32 payloadSize);

#endif
