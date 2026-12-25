#ifndef EFF_SCREEN_COLOR_API_H
#define EFF_SCREEN_COLOR_API_H

#include "type.h"

/* Reads four packed color bytes and draws the screen quad, preserving render
 * state when enabled is nonzero. */
void effMiscDrawScreenColor(const u8 *colors, s32 enabled);

#endif
