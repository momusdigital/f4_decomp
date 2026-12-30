#pragma once
#include "f4_common.h"

// src: RTTI (CombatPathingGoalPolicyWithdraw)
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;
class BGSLoadGameBuffer;
class CombatPathingGoalPolicyWithdraw {
public:
    void* owner;
    float x;
    float y;
    float z;
    float minDistance;
    float maxDistance;
    float angle;
    float weight;
    CombatPathingGoalPolicyWithdraw(const CombatPathingGoalPolicyWithdraw& other)
        : owner(other.owner), x(other.x), y(other.y), z(other.z), minDistance(other.minDistance),
          maxDistance(other.maxDistance), angle(other.angle), weight(other.weight) {}

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *) const;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LoadGame(BGSLoadGameBuffer *);
    static unsigned int GetClassType();
};
