#ifndef Y_LIST_ITEM_WORK_INTERNAL_H
#define Y_LIST_ITEM_WORK_INTERNAL_H
#include "type.h"
#include "member_access.h"

/* The 0x1810-byte item work area stores either paired IDs and quantities
   or a compact ID list. Compaction reads the paired ID after each move. */
typedef struct YListItemRow {
    s16 id;
    s16 quantity;
} YListItemRow;

typedef struct YListItemWork {
    union { u8 rebuildPending; s8 rebuildPendingSigned; };
    s8 kind;
    s16 count;
    s32 filterA;
    s32 filterB;
    s8 order;
    u8 unknown0D;
    union {
        YListItemRow paired[0x600];
        s16 ids[0x600];
    } rows;
} YListItemWork;

/* yListCreate and yListCreateChild allocate this complete work area, then
 * the registered comuDataApply* callbacks consume its pending request. */
typedef char YListItemRowSizeCheck[(sizeof(YListItemRow) == 4) ? 1 : -1];
typedef char YListItemWorkSizeCheck[(sizeof(YListItemWork) == 0x1810) ? 1 : -1];
typedef char YListItemKindCheck[(MEMBER_OFFSET(YListItemWork, kind) == 1) ? 1 : -1];
typedef char YListItemCountCheck[(MEMBER_OFFSET(YListItemWork, count) == 2) ? 1 : -1];
typedef char YListItemFilterACheck[(MEMBER_OFFSET(YListItemWork, filterA) == 4) ? 1 : -1];
typedef char YListItemFilterBCheck[(MEMBER_OFFSET(YListItemWork, filterB) == 8) ? 1 : -1];
typedef char YListItemOrderCheck[(MEMBER_OFFSET(YListItemWork, order) == 0xC) ? 1 : -1];
typedef char YListItemRowsCheck[(MEMBER_OFFSET(YListItemWork, rows) == 0xE) ? 1 : -1];
#endif
