// CombatPathingGoalPolicyCharge: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "types/CombatPathingGoalPolicyFindTargetLocation.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatChargingSearchData;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;
class NiPoint3;

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    int IsGoal(const CombatNavmeshSearchNode &);
    bool GetGoalLocation(NiPoint3 &);
    void Setup(CombatNavmeshSearch *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    NiPointer<CombatChargingSearchData> spSearchData;   // 0x30

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static unsigned int GetClassType();
};   // 0x38
