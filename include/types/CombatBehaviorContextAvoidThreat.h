// CombatBehaviorContextAvoidThreat: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"

class BGSLoadFormBuffer;
class CombatThreat;

class BGSSaveFormBuffer;
class CombatBehaviorContextAvoidThreat : public CombatBehaviorContext<CombatBehaviorContextAvoidThreat>
{
public:
    bool ProcessThreats();
    bool CheckShouldEvade() const;
    bool CheckShouldDodge() const;
    bool CheckShouldAvoid() const;
    bool CheckShouldUseCover() const;
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatThreat> spThreat;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x8
