// CombatPathingGoalPolicySearch: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "shared/CombatPathingGoalPolicy.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;

class NiPoint3;
class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy
{
public:
    float GetHeuristic(const CombatNavmeshSearchNode &);
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x8
    __declspec(align(8)) uint8_t spLOSGridMap[0x8];   // BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>, 0x10
    BSTArray<NiPoint3,BSTArrayHeapAllocator> IgnoreLocationArray;   // 0x18
    NiPoint3 SearchLocation;   // 0x30
    NiPoint3 GoalLocation;   // 0x3c
    __declspec(align(8)) uint8_t spLOSMap[0x8];   // BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount>, 0x48

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    int IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
};   // 0x50
