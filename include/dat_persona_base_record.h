#ifndef DAT_PERSONA_BASE_RECORD_H
#define DAT_PERSONA_BASE_RECORD_H

#include "type.h"
#include "member_access.h"

/* The 14-byte iGpffffb3d4 table supplies init stats, CMM candidates and
 * fusion levels/arcana/inheritance.  Byte 9 is copied to record unknown05. */
typedef struct DatPersonaBaseRow {
    u16 flags;
    u8 arcana;
    u8 level;
    u8 stats[5];
    u8 unknown09;
    u16 inheritance;
    u8 unknown0C[2];
} DatPersonaBaseRow;

typedef char DatPersonaBaseRowSizeCheck[sizeof(DatPersonaBaseRow) == 0xE ? 1 : -1];
typedef char DatPersonaBaseRowStatsCheck[MEMBER_OFFSET(DatPersonaBaseRow, stats) == 4 ? 1 : -1];
typedef char DatPersonaBaseRowInheritanceCheck[MEMBER_OFFSET(DatPersonaBaseRow, inheritance) == 0xA ? 1 : -1];

#endif
