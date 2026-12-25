#ifndef RUNTIME_DEBUG_SITE_INTERNAL_H
#define RUNTIME_DEBUG_SITE_INTERNAL_H

#include "type.h"

/* Retail debug-site hooks carry a source-file pointer and signed line
 * number. The release implementations are no-ops; use one declaration
 * rather than local incompatible pointer or line types. */
void kAssertFail(const void *file, s32 line);
void chkmemAllocSiteTag(const void *file, s32 line);

#endif
