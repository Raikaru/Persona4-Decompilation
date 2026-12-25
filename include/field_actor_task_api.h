#ifndef FIELD_ACTOR_TASK_API_H
#define FIELD_ACTOR_TASK_API_H

#include "type.h"

/* Field movement and actor task owner interfaces. Spawn routines carry actor
 * addresses as guest words; existing task handles are byte-addressed. */
s32 FldAI_SpawnChaser(s32 parent, s32 follower, s32 leader);
s32 FldAI_SpawnPatrol(s32 parent, s32 actor, s32 behavior);
void FldAI_ChaserEnable(u8 *task);
void FldAI_ChaserDisable(u8 *task);
void FldFrameObjSetActive(u8 *task, s32 active);
s32 FldNpcControlReady(u8 *task);
void FldNpcControlFacePlayer(u8 *task);
void FldNpcControlTurnBack(u8 *task);
void FldNpcSetPositionLock(u8 *task, s32 locked);
u8 *FldObjFindFree(void);
void FldPlayerIconSetActive(u8 *task, s32 active);

#endif
