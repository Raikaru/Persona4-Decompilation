#ifndef BTL_PACKET_WORK_CALLBACKS_INTERNAL_H
#define BTL_PACKET_WORK_CALLBACKS_INTERNAL_H

#include "type.h"

/* Scheduler-owned work callbacks. Init and teardown have no result;
 * update returns the dispatcher's nonzero completion word. */
void btlEffectReleaseCdvdHandle(void *work);
u32 btlEffectLoadTable(void *work);
void btlPacketIncUnitCounter(void *work);
void btlPacketDecUnitCounter(void *work);
u32 btlPacketUpdateHpRatio(void *work);
void btlPacketIncUnitCounterAlt(void *work);
void btlPacketDecUnitCounterAlt(void *work);
u32 btlPacketSetHpRatio(void *work);
void btlUnitHoldPendingLookAt(void *work);
void btlUnitReleasePendingLookAt(void *work);
u32 btlUnitLookAtSidePacketUpdate(void *work);

#endif
