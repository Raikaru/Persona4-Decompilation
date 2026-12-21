#ifndef H_CDVD_ARCHIVE_INTERNAL_H
#define H_CDVD_ARCHIVE_INTERNAL_H

#include "type.h"

/* Inline archive records: 0xFC name bytes, a 32-bit byte count, then data.
 * Readers keep their existing size types and alignment rules. */
typedef struct ArchiveEntryHeader
{
    char fileName[252];
    u32 fileSize;
} ArchiveEntryHeader;

void H_Cdvd_RegisterArchiveEntries(u8 *basePath, u8 *archive, s32 singleEntry);

#endif
