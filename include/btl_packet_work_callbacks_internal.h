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

u32 btlUnitEnemyDodgePacketUpdate(void *workData);
u32 btlUnitHidePacketUpdate(void *workData);
u32 btlUnitLookAtUnitPacketUpdate(void *workData);
u32 btlUnitModelFramePacketUpdate(void *workData);
u32 btlUnitModelReleasePacketUpdate(void *workData);
u32 btlUnitResNullifiedPacketUpdate(void *workData);
u32 btlUnitResourceLoadPacketUpdate(void *workData);
u32 btlUnitRotatePacketUpdate(void *workData);
u32 btlUnitRotateTowardUnitPacketUpdate(void *workData);
u32 btlUnitSetLookAtRanges(void *workData);
u32 btlUnitShowPacketUpdate(void *workData);
u32 btlVoiceIdPacketUpdate(void *workData);
u32 btlVoicePacketUpdate(void *workData);
u32 btlVoiceEnablePlaybackPacketUpdate(void *workData);
void btlUnitHoldPendingAnim(void *workData);
void btlUnitReleasePendingAnim(void *workData);
void btlUnitHoldPendingMove(void *workData);
void btlUnitReleasePendingMove(void *workData);
void btlUnitHoldPendingRotate(void *workData);
void btlUnitReleasePendingRotate(void *workData);
void btlSoundRefreshSlotChannel(void *workData);
u32 btlSoundSetSlotChannel(void *workData);
u32 btlActionCachedDispatch(void *workData);
void btlBedCopyRecord(void *workData);
u32 btlBedLoad(void *workData);

u32 btlEffectApplyFadeCustomColor(void *workData);
u32 btlFormationDispatchArgs(void *workData);
u32 btlUnitOverridePacketUpdate(void *workData);
u32 btlBossLoadEndBgmStep(void *workData);

#endif
