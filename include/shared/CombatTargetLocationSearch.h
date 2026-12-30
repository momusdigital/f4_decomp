#pragma once
#include "f4_common.h"

class Actor;
struct BSFastNavmeshTriLocation;
class CombatNavmeshSearch;
class BSSpinLock;
class NiPoint3;
struct CombatTargetLocationSearch {
    // src: PC_PDB_2019
    enum STATE
    {
        NONE,
        FAILED,
        FULL,
        SUCCESS,
    };

    uint64_t aPrefix[13];
    uint32_t eState;
    uint32_t uiGoalLocationIndex;
    uint64_t uiLock;

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool FindGoal(const BSFastNavmeshTriLocation &, const CombatNavmeshSearch *);
    bool CalculateGoalLocations(const CombatNavmeshSearch *);
    bool ReserveGoalLocation(unsigned int);
    static float CalculateActorWidth(Actor *, float);
    static float CalculateActorWidth(float, float);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    const NiPoint3 &QCenter() const;
    unsigned int QTargetID() const;
    void ClearSearchResult();
    BSSpinLock &QResultLock();
    static float CalculateActorSize(Actor *);
    static unsigned int GetClassType();
};
