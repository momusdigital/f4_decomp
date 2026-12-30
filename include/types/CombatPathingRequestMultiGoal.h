// CombatPathingRequestMultiGoal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "types/CombatPathingRequest.h"

class BGSLoadGameBuffer;
struct BSFastNavmeshTriLocation;
class CombatNavmeshSearch;
class CombatPathingLocationWeightedGoal;

class BSPathingLocation;
class CombatPathingRequestMultiGoal : public CombatPathingRequest
{
public:
    virtual ~CombatPathingRequestMultiGoal();
    virtual bool SetupSearch(CombatNavmeshSearch *);
    virtual bool StartSearch(CombatNavmeshSearch *);
    virtual bool FinishSearch(CombatNavmeshSearch *);
    static unsigned int GetClassType();
    virtual void LoadGame(BGSLoadGameBuffer *);

    BSTArray<CombatPathingLocationWeightedGoal,BSTArrayHeapAllocator> GoalArray;   // 0x168
    BSTArray<BSFastNavmeshTriLocation,BSTArrayHeapAllocator> GoalLocationArray;   // 0x180
    unsigned int uiChosenGoal;   // 0x198

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void AddGoal(const BSPathingLocation &, float, float);
    unsigned int QChosenGoal() const;
};   // 0x1a0
