// CombatBehaviorContextGrenade: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "NiPointer.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/CombatBehaviorEventSink.h"
#include "shared/TESObjectWEAP.h"

class BGSLoadFormBuffer;
class CombatProjectileAimController;
class CombatSuppressiveFireRequest;

class BGSEquipIndex;
class BGSSaveFormBuffer;
class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade>, public CombatBehaviorEventSink<CombatBehaviorContextGrenade,CombatSuppressiveFireRequest>
{
public:
    bool StartThrow();
    bool CheckShouldThrow() const;
    bool CheckAim() const;
    float CalcThrowChance() const;
    void ProcessEvent(CombatSuppressiveFireRequest &);
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatProjectileAimController> spAimController;   // 0x8
    BGSObjectInstanceT<TESObjectWEAP> Weapon;   // 0x10
    BGSEquipIndex EquipIndex;   // 0x20
    float fExplosionRadius;   // 0x24
    AITimeStamp fLastThrowTimeStamp;   // 0x28

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    BGSEquipIndex QEquipIndex() const;
    const NiPointer<CombatProjectileAimController> &QAimController() const;
    float QExplosionRadius() const;
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x30
