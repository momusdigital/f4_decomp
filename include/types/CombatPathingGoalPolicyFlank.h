// CombatPathingGoalPolicyFlank: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/CombatPathingGoalPolicyFindTargetLocation.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatFlankingSearchData;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    int IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    NiPointer<CombatFlankingSearchData> spSearchData;   // 0x30
};   // 0x38
