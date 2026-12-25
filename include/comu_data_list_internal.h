#ifndef COMU_DATA_LIST_INTERNAL_H
#define COMU_DATA_LIST_INTERNAL_H

#include "type.h"

/* Unlink a source node, notify the owner, release storage, and return its
 * former successor. The caller retains the existing owner/list byte bases. */
struct NmlistList;
struct NmlistNode;
struct NmlistNode *comuDataRemoveAndReleaseNode(struct NmlistList *owner, struct NmlistList *source, int *nodeStorage);

#endif
