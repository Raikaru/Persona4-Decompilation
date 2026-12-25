#ifndef DAT_PERSONA_PROGRESS_API_H
#define DAT_PERSONA_PROGRESS_API_H

#include "type.h"
struct DatPersonaRecord;

/* Both routines read a full 0x30-byte persona record. */
u32 datPersonaGetExpToNextLevel(struct DatPersonaRecord *persona);
s32 datPersonaCanLevelUp(struct DatPersonaRecord *persona);

#endif
