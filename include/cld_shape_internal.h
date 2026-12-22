#ifndef CLD_SHAPE_INTERNAL_H
#define CLD_SHAPE_INTERNAL_H

#include "nmlist_internal.h"
#include "member_access.h"

/* cldDungeonInDrawFrame allocates each 0x58-byte contour payload. Its
 * draw consumer reads the current vector and a signed index into shape tables. */
typedef struct CldShapeEntry {
    u32 flags;
    union { u32 kind; s32 tableIndex; };
    u32 unknown08;
    u32 mode;
    f32 unknown10;
    f32 duration;
    f32 initial[4];
    f32 current[4];
    f32 previous[4];
    f32 target[4];
} CldShapeEntry;

/* cldDungeonInStart allocates this as 0x10 bytes of inline manager data. */
typedef struct CldShapeWork {
    NmlistManager *list;
    f32 elapsed;
    f32 scale;
    s32 alpha;
} CldShapeWork;

typedef char CldShapeEntrySizeCheck[(sizeof(CldShapeEntry) == 0x58) ? 1 : -1];
typedef char CldShapeEntryIndexCheck[(MEMBER_OFFSET(CldShapeEntry, tableIndex) == 4) ? 1 : -1];
typedef char CldShapeEntryInitialCheck[(MEMBER_OFFSET(CldShapeEntry, initial) == 0x18) ? 1 : -1];
typedef char CldShapeEntryCurrentCheck[(MEMBER_OFFSET(CldShapeEntry, current) == 0x28) ? 1 : -1];
typedef char CldShapeEntryTargetCheck[(MEMBER_OFFSET(CldShapeEntry, target) == 0x48) ? 1 : -1];
typedef char CldShapeWorkSizeCheck[(sizeof(CldShapeWork) == 0x10) ? 1 : -1];

typedef char CldShapeWorkElapsedCheck[(MEMBER_OFFSET(CldShapeWork, elapsed) == 4) ? 1 : -1];
typedef char CldShapeWorkScaleCheck[(MEMBER_OFFSET(CldShapeWork, scale) == 8) ? 1 : -1];
typedef char CldShapeWorkAlphaCheck[(MEMBER_OFFSET(CldShapeWork, alpha) == 0xC) ? 1 : -1];
typedef char CldShapeManagerTailCheck[(MEMBER_OFFSET(NmlistManager, list.tail) == 8) ? 1 : -1];
typedef char CldShapeManagerCountCheck[(MEMBER_OFFSET(NmlistManager, list.count) == 0x10) ? 1 : -1];
typedef char CldShapeNodePrevCheck[(MEMBER_OFFSET(NmlistNode, prev) == 0xC) ? 1 : -1];
typedef char CldShapeNodeDataCheck[(MEMBER_OFFSET(NmlistNode, data) == 0x14) ? 1 : -1];

#endif
