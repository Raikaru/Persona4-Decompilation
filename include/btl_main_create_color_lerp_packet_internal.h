#ifndef BTL_MAIN_CREATE_COLOR_LERP_PACKET_INTERNAL_H
#define BTL_MAIN_CREATE_COLOR_LERP_PACKET_INTERNAL_H

#include "type.h"

struct BtlPacket;
/* Shared declaration of the battle routine. */
struct BtlPacket * btlMainCreateColorLerpPacket(u32 startColor, u32 targetColor, u32 duration);

#endif
