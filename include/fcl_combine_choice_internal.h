#ifndef FCL_COMBINE_CHOICE_INTERNAL_H
#define FCL_COMBINE_CHOICE_INTERNAL_H

#include "type.h"

/* Two interleaved bytes per option: dispatch kind and label-resource offset. */
typedef struct {
    union { u8 kind; s8 signedKind; };
    union { u8 resourceOffset; s8 signedResourceOffset; };
} FclCombineChoice;

typedef char FclCombineChoiceSizeCheck[sizeof(FclCombineChoice) == 2 ? 1 : -1];

#endif
