// CombatBehaviorContextThrow: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "NiPointer.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/TESObjectWEAP.h"

class BGSLoadFormBuffer;
class CombatProjectileAimController;

class BGSSaveFormBuffer;
class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow>
{
public:
    bool StartThrow();
    bool CheckShouldThrow() const;
    float CalcThrowChance() const;
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatProjectileAimController> spAimController;   // 0x0
    BGSObjectInstanceT<TESObjectWEAP> Weapon;   // 0x8
    BGSEquipIndex EquipIndex;   // 0x18
    AITimeStamp fLastThrowTimeStamp;   // 0x1c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x20
