#ifndef DAT_PERSONA_GROWTH_RECORDS_H
#define DAT_PERSONA_GROWTH_RECORDS_H

#include "type.h"
#include "member_access.h"

typedef struct DatPersonaLearnEvent {
    u8 level;
    s8 kind;
    u16 skill;
} DatPersonaLearnEvent;

/* The ordinary row provides five random stat weights and sixteen events.
 * Fixed party rows provide a curve selector, 32 events and five stat gains
 * for each of levels 2 through 99. */
typedef struct DatPersonaGrowthRow {
    u8 weights[5];
    u8 unknown05;
    DatPersonaLearnEvent events[16];
} DatPersonaGrowthRow;

typedef struct DatPersonaPartyGrowthRow {
    u16 curveId;
    u16 unknown02;
    DatPersonaLearnEvent events[32];
    u8 levelGains[98][5];
} DatPersonaPartyGrowthRow;

typedef char DatPersonaLearnEventSize[sizeof(DatPersonaLearnEvent) == 4 ? 1 : -1];
typedef char DatPersonaGrowthRowSize[sizeof(DatPersonaGrowthRow) == 0x46 ? 1 : -1];
typedef char DatPersonaPartyGrowthRowSize[sizeof(DatPersonaPartyGrowthRow) == 0x26E ? 1 : -1];
typedef char DatPersonaGrowthEventOffset[MEMBER_OFFSET(DatPersonaGrowthRow, events) == 6 ? 1 : -1];
typedef char DatPersonaPartyEventOffset[MEMBER_OFFSET(DatPersonaPartyGrowthRow, events) == 4 ? 1 : -1];
typedef char DatPersonaPartyGainsOffset[MEMBER_OFFSET(DatPersonaPartyGrowthRow, levelGains) == 0x84 ? 1 : -1];

#endif
