#ifndef FCL_INDEX_TABLE_INTERNAL_H
#define FCL_INDEX_TABLE_INTERNAL_H

#include "type.h"

/* yListAllocIndexTable allocates 0x62 bytes and initializes the 48 IDs
 * to -1 and count to 0. fclListAddUnique/RemoveId manipulate these
 * halfwords; the fusion picker consumes the same table and also reads
 * the low count byte. Preserve the owner's original byte-pointer API. */
typedef struct FclIndexTable {
    s16 ids[0x30];
    s16 count;
} FclIndexTable;

typedef char FclIndexTableSizeCheck[(sizeof(FclIndexTable) == 0x62) ? 1 : -1];

u8 *yListAllocIndexTable(void);
s32 fclListAddUnique(u8 *list, s32 itemId);
s32 fclListRemoveId(u8 *list, s16 itemId);

#endif
