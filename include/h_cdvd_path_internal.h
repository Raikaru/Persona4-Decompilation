#ifndef H_CDVD_PATH_INTERNAL_H
#define H_CDVD_PATH_INTERNAL_H

#include "type.h"

/* Test a filename without opening a read request. */
u32 H_Cdvd_FileExists(const char *path);

#endif
