#ifndef CMM_DATE_TABLE_INTERNAL_H
#define CMM_DATE_TABLE_INTERNAL_H

#include "type.h"
#include "member_access.h"

/* The cmmMisc date-table searches select 0x24-byte records; cmmItemInfoShow
 * displays their two columns, and cmmDateTableApplyColumnDelta uses the
 * same item ids and signed count deltas. Preserve both value word views. */
typedef struct CmmDateColumn {
    u16 itemFirst;
    s16 deltaFirst;
    u16 itemSecond;
    s16 deltaSecond;
    union { s32 value; u32 valueUnsigned; };
    u16 extraText;
    u16 description;
} CmmDateColumn;

typedef struct CmmDateRecord {
    u8 month, day, specialMonth, specialDay;
    CmmDateColumn columns[2];
} CmmDateRecord;

typedef char CmmDateRecordSizeCheck[(sizeof(CmmDateRecord) == 0x24) ? 1 : -1];
typedef char CmmDateColumnSizeCheck[(sizeof(CmmDateColumn) == 0x10) ? 1 : -1];
typedef char CmmDateRecordColumnsCheck[(MEMBER_OFFSET(CmmDateRecord, columns) == 4) ? 1 : -1];
typedef char CmmDateColumnSecondCheck[(MEMBER_OFFSET(CmmDateColumn, itemSecond) == 4) ? 1 : -1];
typedef char CmmDateColumnValueCheck[(MEMBER_OFFSET(CmmDateColumn, value) == 8) ? 1 : -1];
typedef char CmmDateColumnExtraCheck[(MEMBER_OFFSET(CmmDateColumn, extraText) == 0xC) ? 1 : -1];
typedef char CmmDateColumnDescriptionCheck[(MEMBER_OFFSET(CmmDateColumn, description) == 0xE) ? 1 : -1];

#endif
