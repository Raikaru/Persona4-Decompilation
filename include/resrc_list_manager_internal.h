#ifndef RESRC_LIST_MANAGER_INTERNAL_H
#define RESRC_LIST_MANAGER_INTERNAL_H
#include "type.h"
#include "member_access.h"

struct Resrc;

/* resrcMngCreate allocates a zeroed head word for every P4 resource type.
 * The list allocator uses its resource prefix, while lookup and scene
 * consumers retain their byte-addressed record view. */
enum { RESRC_LIST_MANAGER_COUNT = 22 };
typedef struct ResrcManager {
    union {
        struct Resrc *resLists[RESRC_LIST_MANAGER_COUNT];
        u8 *byteLists[RESRC_LIST_MANAGER_COUNT];
    };
} ResrcManager;
typedef char ResrcListManagerSizeCheck[(sizeof(ResrcManager) == 0x58) ? 1 : -1];
typedef char ResrcListManagerFirstCheck[(MEMBER_OFFSET(ResrcManager, resLists[1]) == 4) ? 1 : -1];
#endif
