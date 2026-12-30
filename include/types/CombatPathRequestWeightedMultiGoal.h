// CombatPathRequestWeightedMultiGoal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/CombatPathRequestMultiGoal.h"

class BGSSaveGameBuffer;
class CombatPath;

class BGSLoadGameBuffer;
class CombatPathRequestWeightedMultiGoal : public CombatPathRequestMultiGoal
{
public:
    void SetupRequest(CombatPath *);
    void SaveGame(BGSSaveGameBuffer *) const;

    BSTArray<float,BSTArrayHeapAllocator> CostArray;   // 0x8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
    void LoadGame(BGSLoadGameBuffer *);
};   // 0x20
