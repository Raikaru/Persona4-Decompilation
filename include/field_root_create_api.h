#ifndef FIELD_ROOT_CREATE_API_H
#define FIELD_ROOT_CREATE_API_H
#include "type.h"

s32 FldRootCreate(u8 *parent, u16 field, u16 room, u16 entry, s16 spawn, s16 direction, s32 sceneFlags, u8 loadMode,
                  s64 secondaryMode, s64 transitionValue, s64 eventId, s64 eventMajor, s64 eventMinor, s64 eventFlags);

#endif
