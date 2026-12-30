#pragma once
#include "f4_common.h"

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;
class CombatPathBuilder;
class CombatPathingRequest;
class CombatPathingGoalPolicy
{
public:
    // src: PC_PDB_2019
    enum RESULT
    {
        NONE,
        GOAL,
        ALTERNATE_GOAL,
        POTENTIAL_GOAL,
        SPLIT,
        WAYPOINT,
        RESULT_COUNT,
    };

    void* pSearch;                  // 00 (reasoned name: the search the policy belongs to)

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsGoal(const CombatNavmeshSearchNode &) const;
    float GetGoalHeuristic(const CombatNavmeshSearchNode &) const;
    float GetHeuristic(const CombatNavmeshSearchNode &) const;
    bool GetGoalLocation(NiPoint3 &) const;
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Update(CombatPathingRequest *);
    CombatPathBuilder &QBuilder() const;
    static unsigned int GenerateClassType(const char *);
};
