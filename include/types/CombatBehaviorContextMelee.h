// CombatBehaviorContextMelee: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstance.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/SubgraphIdentifier.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class CombatAttackData;
class CombatMeleeAimController;

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee>
{
public:
    void Enter();
    const CombatAttackData *StartAttack(Actor &, Actor &);
    const CombatAttackData *StartChargeAttack(Actor &, Actor &);
    bool CheckAttack(Actor &, Actor &, const CombatAttackData &);
    bool CheckLimbCrippled(const CombatAttackData &) const;
    bool CheckAttackRange() const;
    void FinishedAttack(const CombatAttackData *);
    const CombatAttackData *GetAttackData(const BSFixedString &) const;
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    void GatherAttackData();
    void CalculateAnimationData();

    BSTArray<CombatAttackData,BSTArrayHeapAllocator> AttackDataArray;   // 0x0
    BSTArray<CombatAttackData,BSTArrayHeapAllocator> ChargeAttackDataArray;   // 0x18
    int eType;   // 0x30
    float fReach;   // 0x34
    float fMinAttackDistance;   // 0x38
    float fMaxAttackDistance;   // 0x3c
    float fSpeedMult;   // 0x40
    SubgraphIdentifier CurrentEquipmentSet;   // 0x48
    BGSObjectInstance Item;   // 0x50
    BGSEquipIndex EquipIndex;   // 0x60
    NiPointer<CombatMeleeAimController> spAimController;   // 0x68
};   // 0x70
