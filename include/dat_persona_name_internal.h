#ifndef DAT_PERSONA_NAME_INTERNAL_H
#define DAT_PERSONA_NAME_INTERNAL_H

#include "type.h"

/* Name lookups return a guest-address word for the display text; both use signed halfword unit IDs. */
u32 datPersonaNamePart0(s16 unitId);
u32 datPersonaNamePart1(s16 unitId);
u32 datPersonaNamePart1Alt(s16 unitId);

#endif
