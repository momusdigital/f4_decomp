// CombatBehaviorContextGun: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "shared/BGSEquipIndex.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/CombatBehaviorContext.h"
#include "shared/TESObjectWEAP.h"

class BGSLoadFormBuffer;
class CombatProjectileAimController;

class BGSSaveFormBuffer;
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    void Update();
    void Exit();
    int GetAttackType() const;
    int GetDesiredGunState() const;
    bool StartFiring();
    void StopFiring();
    bool StartCharge();
    bool CheckAmmo() const;
    bool CheckDetection() const;
    bool CheckAim() const;
    bool CheckShouldReload() const;
    bool ShouldStartSuppression() const;
    bool ShouldStopSuppression() const;
    float CalcBurstFireTime() const;
    float CalcCooldownTime() const;
    float CalcFireWaitTime() const;
    float CalcFireChargeTime() const;
    float CalcSuppressiveFireTime() const;
    void LoadGame(BGSLoadFormBuffer *);

    AITimer TargetUpdateTimer;   // 0x0
    AITimer GunStateUpdateTimer;   // 0x8
    NiPointer<CombatProjectileAimController> spAimController;   // 0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;   // 0x18
    CombatProjectileAimController *pCurrentAimController;   // 0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;   // 0x28
    BGSEquipIndex EquipIndex;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void StopSuppression();
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x40
