// CombatBehaviorContextCloseMovement: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatTargetLocation;
class CombatTrackTargetAimController;

class CombatBehaviorContextCloseMovement : public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    void Enter();
    bool CheckOutOfRange() const;
    bool CheckOutOfPosition() const;
    bool CheckShouldStop(float);
    bool CheckShouldFallbackToRanged() const;
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatTrackTargetAimController> spAimController;   // 0x0
    NiPointer<CombatTargetLocation> spTargetLocation;   // 0x8
};   // 0x10
