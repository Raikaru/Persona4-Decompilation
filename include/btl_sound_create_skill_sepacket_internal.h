#ifndef BTL_SOUND_CREATE_SKILL_SEPACKET_INTERNAL_H
#define BTL_SOUND_CREATE_SKILL_SEPACKET_INTERNAL_H

#include "type.h"

struct BtlPacket;
/* Shared declaration of the battle routine. */
struct BtlPacket * btlSoundCreateSkillSEPacket(u16 skillId, u16 flags);

#endif
