#ifndef SDK_OT_APPEND_API_H
#define SDK_OT_APPEND_API_H

/* Ordering-table head and submitted records both start with the common next
 * and tail pointers. The payload can be any of the 0x30-byte command forms;
 * accept its address without imposing a particular payload type on callers. */
void PrimAppendNode(void *listAddress, void *nodeAddress);

#endif
