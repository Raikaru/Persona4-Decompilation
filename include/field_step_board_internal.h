#ifndef FIELD_STEP_BOARD_INTERNAL_H
#define FIELD_STEP_BOARD_INTERNAL_H

#include "type.h"

/* Save or restore the selected field step's board state. */
s32 fldStepSaveBoard(s32 stepIndex);
s32 fldStepRestoreBoard(s32 stepIndex);

#endif
