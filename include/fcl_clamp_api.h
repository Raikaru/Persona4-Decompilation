#ifndef FCL_CLAMP_API_H
#define FCL_CLAMP_API_H

#include "type.h"

/* Mode 0 is unclamped, 1 selects the limit, other modes select the wrapped value. */
s32 fclAddClamped(s32 value, s32 increment, s32 limit, s32 wrappedValue, s8 mode);
s32 fclSubClamped(s32 value, s32 decrement, s32 limit, s32 wrappedValue, s8 mode);

#endif
