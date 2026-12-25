#ifndef Y_LIST_CREATE_API_H
#define Y_LIST_CREATE_API_H

#include "type.h"

/* Create list task work with signed byte kind/order and a guest parent word. */
void yListCreate(s32 filterA, s32 filterB, s8 kind, s8 order);
void *yListCreateChild(s32 parent, s32 filterA, s32 filterB, s8 kind, s8 order);

#endif
