// CombatMotionStateChangeEvent: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatEventT.h"

class CombatMotionStateChangeEvent : public CombatEventT<CombatMotionStateChangeEvent>
{
public:
    __declspec(align(8)) uint8_t rActor[0x8];   // Actor &, 0x0
    int ePreviousState;   // 0x8
    int eNewState;   // 0xc
};   // 0x10
