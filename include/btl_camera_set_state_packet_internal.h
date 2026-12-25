#ifndef BTL_CAMERA_SET_STATE_PACKET_INTERNAL_H
#define BTL_CAMERA_SET_STATE_PACKET_INTERNAL_H

#include "type.h"

struct BtlAction;
struct BtlPacket;
/* Create the camera state-change packet for an action and halfword state. */
struct BtlPacket * btlCameraCreateSetStatePacket(struct BtlAction * action, u16 state);

#endif
