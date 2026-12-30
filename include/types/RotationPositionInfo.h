// RotationPositionInfo: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/NiQuaternion.h"

struct RotationPositionInfo
{
public:
    NiPoint3 Position;   // 0x0
    NiQuaternion Rotation;   // 0xc
};   // 0x1c
