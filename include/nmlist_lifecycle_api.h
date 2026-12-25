#ifndef NMLIST_LIFECYCLE_API_H
#define NMLIST_LIFECYCLE_API_H

#include "type.h"

/* Destroys the actual byte-addressed list-manager allocation. */
void nmListDestroyManager(u8 *manager);

#endif
