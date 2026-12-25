#ifndef SCR_AI_STATE_API_H
#define SCR_AI_STATE_API_H

#include "type.h"

/* The current script's action/context address, stored in its guest word. */
u8 *scrGetAiState(void);

#endif
