#ifndef DAT_SCRIPT_VALUE_INTERNAL_H
#define DAT_SCRIPT_VALUE_INTERNAL_H

#include "type.h"

/* Writes the saved unsigned script-value word; this setter does not return a value. */
void datSetScriptValue(s32 index, u32 value);

#endif
