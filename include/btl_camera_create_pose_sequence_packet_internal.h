#ifndef BTL_CAMERA_CREATE_POSE_SEQUENCE_PACKET_INTERNAL_H
#define BTL_CAMERA_CREATE_POSE_SEQUENCE_PACKET_INTERNAL_H

#include "type.h"

/* Shared declaration of the battle routine. */
u8 * btlCameraCreatePoseSequencePacket(s32 action, u8 * firstPosition, u8 * firstFocus, f32 firstValue, u8 * secondPosition, u8 * secondFocus, f32 secondValue, f32 duration);

#endif
