#ifndef FM_GSL_POOL_API_H
#define FM_GSL_POOL_API_H
#include "type.h"
/* Remove a linked pool node and return the payload after its two link words. */
s32 *fmGslContPopNode(s32 listAddress);
#endif
