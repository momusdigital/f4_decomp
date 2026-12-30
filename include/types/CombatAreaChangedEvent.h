// CombatAreaChangedEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatEventT.h"

class CombatAreaChangedEvent : public CombatEventT<CombatAreaChangedEvent>
{
public:
    __declspec(align(8)) uint8_t rActor[0x8];   // Actor &, 0x0
};   // 0x8
