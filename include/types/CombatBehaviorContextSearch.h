// CombatBehaviorContextSearch: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"
#include "types/BGSWorldLocation.h"

class BGSLoadFormBuffer;
class CombatCoverLocation;
class CombatSearchLocation;

class BGSSaveFormBuffer;
class CombatBehaviorContextSearch : public CombatBehaviorContext<CombatBehaviorContextSearch>
{
public:
    void Enter();
    void Exit();
    bool FindSearchLocation(CombatSearchLocation &);
    bool CheckForNewSearchLocation();
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x0
    BGSWorldLocation InvestigateLocation;   // 0x8
    AITimer CheckInterruptTimer;   // 0x20
    AITimeStamp fCurrentSearchStartTimeStamp;   // 0x28
    unsigned int uiCurrentSearchPriority;   // 0x2c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    unsigned int QCurrentSearchPriority() const;
    void SetCoverLocation(CombatCoverLocation *);
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x30
