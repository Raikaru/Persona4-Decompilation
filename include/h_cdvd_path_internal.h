#ifndef H_CDVD_PATH_INTERNAL_H
#define H_CDVD_PATH_INTERNAL_H

#include "type.h"

/* Test a filename without opening a read request. */
u32 H_Cdvd_FileExists(const char *path);

/* Path utilities implemented by h_cdvd.c; all output buffers hold text. */
void H_Cdvd_BuildPathUppercase(const char *src, char *dst);
void H_Cdvd_SplitPath(const char *path, char *fileNameDst, char *dirDst);
s32 H_Cdvd_BuildVolumePaths(const char *path, char *fileNameDst, char *dirDst);
void H_Cdvd_NormalizePath(const char *src, char *dst);
void H_Cdvd_SelectDirectory(const char *dir);

#endif
