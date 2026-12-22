#ifndef H_CDVD_LOOKUP_INTERNAL_H
#define H_CDVD_LOOKUP_INTERNAL_H

#include "type.h"

/* Implemented in Kernel/sdkCdvd.c: the path and returned request value are
 * guest-width words. Path value 1 is a sentinel. A matching record provides
 * its slot through the nullable output pointer. */
s32 H_Cdvd_LookupRequest(s32 pathAddress, s32 *slot);

#endif
