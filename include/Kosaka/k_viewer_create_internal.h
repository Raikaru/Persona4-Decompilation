#ifndef K_VIEWER_CREATE_INTERNAL_H
#define K_VIEWER_CREATE_INTERNAL_H

#include "type.h"

/* Return the viewer task's guest-word handle, or zero on allocation failure. */
s32 FldViewerCreate(s32 parentTask);
s32 K_Viewer_Create(s32 parentTask);

#endif
