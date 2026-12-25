#ifndef BTL_UNIT_PACKET_HOOKS_INTERNAL_H
#define BTL_UNIT_PACKET_HOOKS_INTERNAL_H

#include "type.h"

/* Unit packet lifecycle owners. These callbacks are registered only as
 * init/teardown hooks and do not return a completion value. Concrete work
 * types stay in the owners, behind the dispatcher's void* boundary. */
void btlUnitHoldPendingPair(void *work);
void btlUnitReleasePendingPair(void *work);
void btlUnitHoldPendingMotionRequest(void *work);
void btlUnitReleasePendingMotionRequest(void *work);
void btlUnitHoldPendingResNullified(void *work);
void btlUnitReleasePendingResNullified(void *work);
void btlUnitHoldPendingUnit(void *work);
void btlUnitReleasePendingUnit(void *work);
void btlUnitHoldPendingEnemyDodge(void *work);
void btlUnitReleasePendingEnemyDodge(void *work);
void btlUnitHoldPendingMotionSettle(void *work);
void btlUnitReleasePendingMotionSettle(void *work);
void btlUnitHoldPendingModelFrame(void *work);
void btlUnitReleasePendingModelFrame(void *work);
void btlUnitHoldPendingMotionSpeed(void *work);
void btlUnitReleasePendingMotionSpeed(void *work);
void btlUnitHoldPendingModelRelease(void *work);
void btlUnitReleasePendingModelRelease(void *work);
void btlUnitHoldPendingColor(void *work);
void btlUnitReleasePendingColor(void *work);
void btlUnitHoldPendingShow(void *work);
void btlUnitReleasePendingShow(void *work);
void btlUnitHoldPendingHide(void *work);
void btlUnitReleasePendingHide(void *work);
void btlUnitResourceLoadPacketInit(void *work);
void btlUnitReleasePendingResourceLoad(void *work);
void btlUnitHoldPendingLookAtUnits(void *work);
void btlUnitReleasePendingLookAtUnits(void *work);

#endif
