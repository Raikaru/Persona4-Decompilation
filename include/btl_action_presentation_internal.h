#ifndef BTL_ACTION_PRESENTATION_INTERNAL_H
#define BTL_ACTION_PRESENTATION_INTERNAL_H

#include "type.h"

struct BtlAction;
/* Enqueue presentation cleanup packets under the action UID. */
void btlActionFinishPresentation(struct BtlAction *action);

#endif
