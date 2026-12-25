#ifndef H_MAESTRO_INTERNAL_H
#define H_MAESTRO_INTERNAL_H

#include "type.h"

/* The request starts with its signed 16-bit decoder state. */
u32 hMaestroDecodeIsReady(s16 *state);

#endif
