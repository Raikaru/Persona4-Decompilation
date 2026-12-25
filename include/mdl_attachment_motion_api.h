#ifndef MDL_ATTACHMENT_MOTION_API_H
#define MDL_ATTACHMENT_MOTION_API_H

#include "type.h"

/* Attached model slots use unsigned halfword indices; wrapper fields use guest words. */
void mdlDetachSlotModel(u8 *model, u16 slotIndex);
void mdlSetAttachedSlotValue(u8 *model, u16 slotIndex, s32 frameId);
f32 mdlGetLayerKeyTime(void *model, s32 layer, s64 animationIndex);
void mdlClearWrapperHandle(s32 wrapper);
void mdlSetWrapperValue(s32 wrapper, u32 value);
void mdlTickMotionState(u8 *state);

#endif
