// CombatPathingGoalPolicyFindTargetLocation: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatTargetLocationSearch.h"
#include "types/CombatPathingGoalPolicyStandard.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard
{
public:
    void Setup(CombatNavmeshSearch *);
    bool IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;   // 0x28
};   // 0x30
