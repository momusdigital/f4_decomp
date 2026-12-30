// CombatBehaviorContextMovementRequest: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"

class BGSLoadFormBuffer;
class CombatMovementRequest;

class BGSSaveFormBuffer;
class CombatBehaviorContextMovementRequest : public CombatBehaviorContext<CombatBehaviorContextMovementRequest>
{
public:
    void SetRequest(CombatMovementRequest *);
    bool ClearRequest();
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatMovementRequest> spRequest;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x8
