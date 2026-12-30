// CombatPathingGoalPolicyReturnToCombatArea: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "types/CombatPathingGoalPolicyLocation.h"

class CombatArea;

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class CombatPathingGoalPolicyReturnToCombatArea : public CombatPathingGoalPolicyLocation
{
public:
    NiPointer<CombatArea> spCombatArea;   // 0x28
    NiPoint3 GoalLocation;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsGoal(const CombatNavmeshSearchNode &);
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
};   // 0x40
