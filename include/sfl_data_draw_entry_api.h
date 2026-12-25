#ifndef SFL_DATA_DRAW_ENTRY_API_H
#define SFL_DATA_DRAW_ENTRY_API_H

#include "type.h"

/* The panel entry dispatcher receives the two coordinate words by value,
 * and interprets their bits separately for each kind. */
typedef struct {
    s32 lo;
    s32 hi;
} SflEntryPosition;

void sflDataDrawEntry(SflEntryPosition position, f32 depth, s32 opacity, s16 *state);

#endif
