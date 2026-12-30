// CombatBehaviorWatchTarget: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/CombatBehaviorMovementIdle.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatTrackTargetAimController;

class CombatBehaviorWatchTarget : public CombatBehaviorMovementIdle
{
public:
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatTrackTargetAimController> spAimController;   // 0x8
};   // 0x10
