#ifndef H_CDVD_DIRECTORY_INTERNAL_H
#define H_CDVD_DIRECTORY_INTERNAL_H

#include "type.h"

/* Acquire a reference to the directory node for this path. */
u8 *H_Cdvd_AcquireDirectory(u8 *path, s32 flags);

#endif
