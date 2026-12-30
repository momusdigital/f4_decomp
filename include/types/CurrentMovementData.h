// CurrentMovementData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3A.h"

struct CurrentMovementData
{
public:
    NiPoint3A MovementSpeed;   // 0x0
    NiPoint3A RotationSpeed;   // 0x10
};   // 0x20
