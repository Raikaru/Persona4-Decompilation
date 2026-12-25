#ifndef FR_FONT_COPY_INTERNAL_H
#define FR_FONT_COPY_INTERNAL_H

#include "type.h"

/* Copies a source string into a zero-filled destination of maxlen bytes. */
void frFontExCopyString(char *src, char *dst, s32 maxlen);

#endif
