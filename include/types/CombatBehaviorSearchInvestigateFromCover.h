// CombatBehaviorSearchInvestigateFromCover: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorIdle.h"

class CombatAimController;

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorSearchInvestigateFromCover : public CombatBehaviorIdle
{
public:
    void Enter();

    NiPointer<CombatAimController> spAimController;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x10
