// CombatTargetLocationData: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/CombatTargetLocationAngle.h"

struct CombatTargetLocationData
{
public:
    unsigned int uiTriangleKey;   // 0x0
    CombatTargetLocationAngle Angle;   // 0x4
    NiPoint3 Location;   // 0x14
};   // 0x20
