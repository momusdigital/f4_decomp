// CombatBehaviorContextCover: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorContext.h"

class BGSLoadFormBuffer;
class CombatCoverLocation;
class CombatSuppressiveFireBehavior;
class CombatSuppressiveFireRequest;
class NiPoint3;

class BGSSaveFormBuffer;
class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover>
{
public:
    void Enter();
    void Update();
    void Exit();
    bool CheckCoverLocation(const CombatCoverLocation *) const;
    void EnteredCoverLocation(CombatCoverLocation *);
    void ChangeCoverStance(int, bool);
    float CalcChangeStanceChance() const;
    float CalcChangePositionChance() const;
    float CalcCoverAdvanceChance() const;
    float CalcCoverFlankChance() const;
    float CalcChangeCoverChance() const;
    float CalcCoverPairedRushChance() const;
    float CalcBlindFireChance() const;
    float CalcCoverWaitTime() const;
    bool CanBlindFire() const;
    bool ShouldMoveInCover() const;
    bool UpdateCoverLocationData();
    bool CheckAtCoverLocation() const;
    bool CheckShouldFail() const;
    bool StartAttackFromCover();
    void StopAttackFromCover();
    void SetAttackFromCoverResult(bool);
    bool CheckSuppressiveFireAvailable() const;
    bool RequestSuppressiveFire(const NiPoint3 &, NiPointer<CombatSuppressiveFireBehavior> &) const;
    float CalculateSuppressiveFireScore(const CombatSuppressiveFireRequest &) const;
    bool StartSuppressiveFireBehavior(CombatSuppressiveFireRequest &);
    float GetTimeInCover() const;
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatCoverLocation> spCoverLocation;   // 0x0
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;   // 0x8
    AITimer UpdateTimer;   // 0x10
    AITimeStamp fEnteredCoverTimeStamp;   // 0x18
    AITimeStamp fAttackedFromCoverTimeStamp;   // 0x1c
    unsigned char ucAttackFromCoverFailedCount;   // 0x20
    bool bAttackLocationThreatened;   // 0x21
    bool bAttackLocationInvalid;   // 0x22

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void LeaveCoverLocation();
    void StopSuppressiveFireBehavior();
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0x28
