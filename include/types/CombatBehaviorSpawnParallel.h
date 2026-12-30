// CombatBehaviorSpawnParallel: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/CombatBehaviorParallel.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatBehaviorSpawnParallel : public CombatBehaviorParallel
{
public:
    void Enter();

    unsigned int uiCount;   // 0x20

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
};   // 0x28
