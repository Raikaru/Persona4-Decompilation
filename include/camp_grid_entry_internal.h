#ifndef CAMP_GRID_ENTRY_INTERNAL_H
#define CAMP_GRID_ENTRY_INTERNAL_H

#include "type.h"
#include "member_access.h"

/* Camp/Persona/Radar grid producers use the same 0x14-byte record.
 * datCommunityEntryStep changes the palette ID and its countdown;
 * cmpGridCellFade consumes the column, row and dimensions. */
typedef struct CampGridEntry {
    union {
        s32 unk0;
        struct {
            union { s16 id; s16 kind; };
            union { s16 countdown; s16 reserved; u8 pad2[2]; };
        };
    };
    s32 column;
    s32 row;
    s32 columns;
    s32 rows;
} CampGridEntry;

typedef char CampGridEntrySizeCheck[sizeof(CampGridEntry) == 0x14 ? 1 : -1];
typedef char CampGridEntryCountdownCheck[MEMBER_OFFSET(CampGridEntry, countdown) == 2 ? 1 : -1];
typedef char CampGridEntryColumnCheck[MEMBER_OFFSET(CampGridEntry, column) == 4 ? 1 : -1];
typedef char CampGridEntryRowsCheck[MEMBER_OFFSET(CampGridEntry, rows) == 0x10 ? 1 : -1];

#endif
