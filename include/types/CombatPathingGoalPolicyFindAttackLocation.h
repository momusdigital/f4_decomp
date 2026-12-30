// CombatPathingGoalPolicyFindAttackLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/CombatRange.h"
#include "types/CombatPathingGoalPolicyLocation.h"

class CombatAimController;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatPathingGoalPolicyFindAttackLocation : public CombatPathingGoalPolicyLocation
{
public:
    int IsGoal(const CombatNavmeshSearchNode &);
    float GetHeuristic(const CombatNavmeshSearchNode &) const;
    void Setup(CombatNavmeshSearch *);
    unsigned int CalculateKey(const NiPoint3 &);

    NiPointer<CombatAimController> spAimController;   // 0x28
    CombatRange OptimalRange;   // 0x30
    CombatRange MaximumRange;   // 0x38
    NiPointer<Actor> spAttacker;   // 0x40
    NiPointer<Actor> spTarget;   // 0x48
    NiPoint3 LOSLocationOffset;   // 0x50
    NiPoint3 GoalLocation;   // 0x5c
    __declspec(align(8)) uint8_t NodeMap[0x30];   // BSTHashMap<unsigned int,CombatNavmeshSearchNode,BSTDefaultScatterTable>, 0x68

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
};   // 0x98
