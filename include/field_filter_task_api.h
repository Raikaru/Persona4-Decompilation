#ifndef FIELD_FILTER_TASK_API_H
#define FIELD_FILTER_TASK_API_H

#include "type.h"

/* Environment task setters retain the supplied word values. */
void FldFilterSetPrimary(u8 *task, s32 value);
void FldFilterSetSecondary(u8 *task, s32 value);
void FldFilterSetTertiary(u8 *task, s32 value);
void FldFilterSetIntensity(u8 *task, s32 value);

#endif
