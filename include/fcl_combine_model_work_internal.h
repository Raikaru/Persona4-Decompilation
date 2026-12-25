#ifndef FCL_COMBINE_MODEL_WORK_INTERNAL_H
#define FCL_COMBINE_MODEL_WORK_INTERNAL_H

#include "type.h"
#include "member_access.h"

/* Child model work used by the model setters and the combine menu/detail view. */
typedef struct FclCombineModelWork {
    s8 state;
    s8 selectionFlag; /* menu sets 1; selected-name draw clears it */
    u8 pad2[2];
    u8 cleared;
    u8 initialized;
    s8 ready;
    u8 pad7;
    u16 modelId;
    u8 padA[2];
    u8 *model;
    s32 modelData;
    u8 *resource;
    u8 pad18[0x10];
    s8 kind;
    u8 pad29[7];
    u8 matrix[0x40];
    u8 pad70[0x70];
    s32 viewState;
    s32 viewCounter;
    u8 padE8[4];
    u8 *firstSprite;
    u8 *secondSprite;
} FclCombineModelWork;

typedef char FclCombineModelWorkSizeCheck[sizeof(FclCombineModelWork) == 0xF4 ? 1 : -1];
typedef char FclCombineModelFlagOffsetCheck[MEMBER_OFFSET(FclCombineModelWork, selectionFlag) == 1 ? 1 : -1];
typedef char FclCombineModelClearedOffsetCheck[MEMBER_OFFSET(FclCombineModelWork, cleared) == 4 ? 1 : -1];

#endif
