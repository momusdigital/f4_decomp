// CombatBehaviorSearchTakeCover: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class BGSLoadFormBuffer;
class CombatAimController;
class CombatCoverLocation;
class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatPath;

class BGSSaveFormBuffer;
class CombatBehaviorSearchTakeCover : public CombatBehaviorAction
{
public:
    void Enter();
    void Update();
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatPath> spPath;   // 0x0
    NiPointer<CombatCoverSearch> spCoverSearch;   // 0x8
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;   // 0x10
    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x18
    NiPointer<CombatAimController> spAimController;   // 0x20
    AITimer WaitTimer;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x30
