// CombatAnimationEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "shared/CombatEventT.h"

class CombatAnimationEvent : public CombatEventT<CombatAnimationEvent>
{
public:
    __declspec(align(8)) uint8_t rActor[0x8];   // Actor &, 0x0
    BSFixedString Event;   // 0x8
    BSFixedString Payload;   // 0x10
};   // 0x18
