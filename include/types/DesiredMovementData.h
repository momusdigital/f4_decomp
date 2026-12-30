// DesiredMovementData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3A.h"

struct DesiredMovementData
{
public:
    NiPoint3A Position;   // 0x0
    NiPoint3A Orientation;   // 0x10
    NiPoint3A MovementSpeed;   // 0x20
    NiPoint3A RotationSpeed;   // 0x30
};   // 0x40
