// CombatPathingSearchPolicyCovered: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "shared/CombatPathingSearchPolicyStandard.h"

struct BSFastNavmeshEdgeHandle;
class CombatNavmeshSearchNode;

class NiPoint3;
class CombatPathingSearchPolicyCovered : public CombatPathingSearchPolicyStandard
{
public:
    float CalculateCost(const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float) const;

    NiPoint3 Start;   // 0x18
    float fDirection;   // 0x24

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetData(const NiPoint3 &, const NiPoint3 &);
    static unsigned int GetClassType();
};   // 0x28
