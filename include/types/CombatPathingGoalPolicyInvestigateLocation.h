// CombatPathingGoalPolicyInvestigateLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "types/CombatPathingGoalPolicyLocation.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatCoverSearch;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;

class CombatPathingGoalPolicyInvestigateLocation : public CombatPathingGoalPolicyFindCover
{
public:
    void SetData(CombatCoverSearch *, float);
    void Setup(CombatNavmeshSearch *);
    int IsGoal(const CombatNavmeshSearchNode &) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode &) const;
    float GetHeuristic(const CombatNavmeshSearchNode &) const;
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    CombatPathingGoalPolicyLocation GoalLocation;   // 0x10
    float fLOSDistance;   // 0x38
};   // 0x40
