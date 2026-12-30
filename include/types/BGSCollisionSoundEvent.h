// BGSCollisionSoundEvent: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

struct BGSCollisionSoundEvent
{
public:
    const unsigned int Material1;   // 0x0
    const unsigned int Material2;   // 0x4
    const NiPoint3 Location;   // 0x8
    const float fVelocity;   // 0x14
};   // 0x18
