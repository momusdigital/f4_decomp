// CombatMovementAnimation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/CombatAnimation.h"

class CombatMovementAnimation : public CombatAnimation
{
public:
    bool FindAnimation(float, float, float, float);
    bool Execute();

    NiPoint3 MovementVector;   // 0x88
    NiPoint3 EndLocation;   // 0x94
    float fMovementDirection;   // 0xa0
    float fMovementDistance;   // 0xa4
};   // 0xa8
