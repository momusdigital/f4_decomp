// CombatPathingGoalPolicyFollow: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "shared/BSTTuple3.h"
#include "types/CombatPathingGoalPolicyStandard.h"
#include "types/CombatPathingSolution.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatNavmeshSearch;
class CombatNavmeshSearchNode;

class CombatPathingRequest;
class CombatPathingGoalPolicyFollow : public CombatPathingGoalPolicyStandard
{
public:
    void Setup(CombatNavmeshSearch *);
    int IsGoal(const CombatNavmeshSearchNode &);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);

    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x28
    float fTargetAimHeading;   // 0x2c
    float fTargetRadius;   // 0x30
    float fDistance;   // 0x34
    BSTArray<BSTTuple3<unsigned int,float,NiPoint3>,BSTArrayHeapAllocator> GoalLocationArray;   // 0x38
    unsigned int uiDesiredGoalIndex;   // 0x50
    unsigned int uiCurrentGoalIndex;   // 0x54
    CombatPathingSolution TargetPath;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Update(CombatPathingRequest *);
};   // 0x68
