#ifndef CAMP_MENU_SELECTION_API_H
#define CAMP_MENU_SELECTION_API_H

#include "type.h"

/* Selection setters save the previous cursor and update the current slot. */
s32 cmpPersonaSetSelection(s16 *work, s32 slotIndex, s32 selection);
s32 cmpSystemSetSelection(s32 work, s32 mode, s16 selection);

#endif
