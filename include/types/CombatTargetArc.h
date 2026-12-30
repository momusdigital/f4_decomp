// CombatTargetArc: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatTargetLocationAngle.h"

class CombatTargetLocation;

class CombatTargetArc : public CombatTargetLocationAngle
{
public:
    CombatTargetLocation *pTargetLocation;   // 0x10

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    CombatTargetLocation *QTargetLocation() const;
    bool QFree() const;
};   // 0x18
