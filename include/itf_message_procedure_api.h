#ifndef ITF_MESSAGE_PROCEDURE_API_H
#define ITF_MESSAGE_PROCEDURE_API_H

#include "type.h"

/* Procedure parameter selectors use the window handle word and signed index. */
s32 itfMesWindowGetProcedureParam(s32 handle, s32 index);
void itfMesWindowSetProcedureParam(s32 handle, s32 index, s32 value);

#endif
