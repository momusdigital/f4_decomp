#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathingGoalPolicyFindValidLocation)
class BGSLoadGameBuffer;
class CombatNavmeshSearchNode;
class BGSSaveGameBuffer;
class CombatPathingGoalPolicyFindValidLocation {
public:
    void* owner;
    float x;
    float y;
    float z;
    bool found;
    CombatPathingGoalPolicyFindValidLocation(const CombatPathingGoalPolicyFindValidLocation& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), found(other.found) {}

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsGoal(const CombatNavmeshSearchNode &);
    void LoadGame(BGSLoadGameBuffer *);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveGameBuffer *) const;
};
