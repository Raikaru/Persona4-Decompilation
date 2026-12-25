#ifndef RESRC_LIST_HEAD_INTERNAL_H
#define RESRC_LIST_HEAD_INTERNAL_H

#include "type.h"

/* Return the resource list for the supplied byte-sized kind. */
struct Resrc;
struct ResrcManager;
struct Resrc *resrcMngGetListHead(struct ResrcManager *resManager, u8 resType);

#endif
