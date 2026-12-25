#ifndef MDL_EFFECT_LIST_API_H
#define MDL_EFFECT_LIST_API_H
#include "type.h"

struct MdlEffectListNode;
struct MdlFileAttachment;

/* The separately allocated list head is one guest pointer word. Secondary
 * attachments are distinct wrapper records with their own reference counts. */
typedef struct MdlEffectListHead {
    struct MdlEffectListNode *node;
} MdlEffectListHead;

typedef char MdlEffectListHeadSize[(sizeof(MdlEffectListHead) == 4) ? 1 : -1];

MdlEffectListHead *mdlEffectListCreate(void);
MdlEffectListHead *mdlEffectListCopy(MdlEffectListHead *source);
void mdlEffectListDestroy(MdlEffectListHead *list);
void mdlEffectListClear(MdlEffectListHead *list);
struct MdlEffectListNode *mdlEffectListAppendBlock(MdlEffectListHead *list, s32 source, u32 size, u16 matrixIndex, u32 flags);
struct MdlEffectListNode *mdlEffectListAppendNode(MdlEffectListHead *list, struct MdlEffectListNode *sourceNode, u16 matrixIndex);
void mdlEffectListBuildTransforms(MdlEffectListHead *list, u8 *model);
void mdlEffectListInvokeEach(s32 context, MdlEffectListHead *list);
void mdlEffectListCallFlagged(MdlEffectListHead *list, s32 unusedIndex);
void mdlEffectListSetColor(MdlEffectListHead *list, s32 *color);
void mdlEffectListSetUniformScale(MdlEffectListHead *list, f32 *scale);
void mdlEffectListReleaseNodes(MdlEffectListHead *list);
void mdlEffectListRefreshHandles(MdlEffectListHead *list);
void mdlEffectListReleaseHandles(MdlEffectListHead *list);
struct MdlFileAttachment *mdlEffectListWrapCopy(s32 source, s32 size);
struct MdlFileAttachment *mdlEffectListWrapShared(struct MdlFileAttachment *source);

#endif
