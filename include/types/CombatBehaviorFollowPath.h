// CombatBehaviorFollowPath: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class CombatPath;

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorFollowPath : public CombatBehaviorAction
{
public:
    void Enter();

    NiPointer<CombatPath> spPath;   // 0x0

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Update();
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x8
