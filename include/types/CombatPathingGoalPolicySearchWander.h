// CombatPathingGoalPolicySearchWander: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/CombatPathingGoalPolicy.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;

class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    int IsGoal(const CombatNavmeshSearchNode &);
    float GetHeuristic(const CombatNavmeshSearchNode &);
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    __declspec(align(4)) uint8_t hActor[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x8
    __declspec(align(8)) uint8_t spLOSGridMap[0x8];   // BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>, 0x10
    NiPoint3 WanderLocation;   // 0x18
    __declspec(align(8)) uint8_t spLOSMap[0x8];   // BSTSmartPointer<BSPathingLOSMap,BSTSmartPointerIntrusiveRefCount>, 0x28
};   // 0x30
