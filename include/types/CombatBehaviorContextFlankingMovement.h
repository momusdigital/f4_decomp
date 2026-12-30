// CombatBehaviorContextFlankingMovement: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatTargetLocation;

class CombatBehaviorContextFlankingMovement : public CombatBehaviorContext<CombatBehaviorContextFlankingMovement>
{
public:
    bool CheckShouldStalk() const;
    bool CheckShouldStop(float);
    bool CheckShouldDistract() const;
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatTargetLocation> spTargetLocation;   // 0x0
};   // 0x8
