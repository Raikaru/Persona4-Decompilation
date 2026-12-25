#ifndef CMM_PERSONA_NAME_RECORD_H
#define CMM_PERSONA_NAME_RECORD_H
#include "type.h"
#include "member_access.h"
typedef struct CmmPersonaNameRecord {
    u8 nameStorage[0x40];
    u16 personaId;
} CmmPersonaNameRecord;
typedef char CmmPersonaNameRecordSize[sizeof(CmmPersonaNameRecord) == 0x42 ? 1 : -1];
typedef char CmmPersonaNameRecordIdOffset[MEMBER_OFFSET(CmmPersonaNameRecord, personaId) == 0x40 ? 1 : -1];
u8 *cmmPersonaRecord(s32 personaId);
#endif
