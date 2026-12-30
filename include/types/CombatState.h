// CombatState: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiPointer.h"

class Actor;
class BGSLoadFormBuffer;
class BGSWorldLocation;
class CombatController;
class CombatThreat;
class CombatUnreachableTarget;
class DetectionState;
class NiPoint3;
class Projectile;
class TESBoundObject;
class TESObjectREFR;
class UnreachableLocation;

class AITimeStamp;
class BGSSaveFormBuffer;
class TESObjectWEAP;
class CombatState
{
public:
    void DoInitialUpdate();
    void Update();
    void UpdateLow();
    void StartedRangedAttack();
    void FiredProjectile(Projectile *);
    void DamagedByAttacker(Actor *, float);
    void ActivatedReference(TESObjectREFR *, TESBoundObject *, int, bool);
    void Disarmed();
    void TargetChanged();
    bool QTargetLost() const;
    bool GetTargetLastSeenLocation(NiPoint3 &) const;
    bool GetTargetLastVisibleLocation(NiPoint3 &) const;
    bool GetTargetLastDetectedLocation(NiPoint3 &) const;
    bool GetTargetLastKnownLocation(NiPoint3 &) const;
    bool GetTargetLastSuspectedLocation(NiPoint3 &) const;
    const NiPoint3 &GetTargetLocation() const;
    bool CheckTargetEngaged() const;
    bool CheckTargetRecentlySeen() const;
    CombatThreat *GetAnticipatedThreat(unsigned int) const;
    void UpdateAnticipatedThreats();
    void UpdateMissedThreats();
    bool CheckMovement(const BGSWorldLocation &);
    void UpdateThreatRatio();
    bool CheckShouldFlee() const;
    bool CheckShouldHide() const;
    void UpdateDetection(Actor *, const DetectionState *);
    const CombatUnreachableTarget *GetUnreachableTarget(Actor *) const;
    float GetUnreachableTargetDistance(Actor *) const;
    unsigned int QUnreachableTargetCount() const;
    void ModifyUnreachableTargetDistance(Actor *, const BGSWorldLocation &, float, bool);
    void LoadGame(BGSLoadFormBuffer *);

    BSTArray<CombatUnreachableTarget,BSTArrayHeapAllocator> UnreachableTargetArray;   // 0x0
    CombatController *pCombatController;   // 0x18
    bool bTargetDetected;   // 0x20
    bool bTargetLost;   // 0x21
    bool bTargetKnown;   // 0x22
    bool bTargetSuspected;   // 0x23
    bool bTargetInvestigated;   // 0x24
    bool bTargetConfirmed;   // 0x25
    bool bTargetLOS;   // 0x26
    bool bTarget360LOS;   // 0x27
    bool bTargetObstructed;   // 0x28
    int eTargetLOSLocation;   // 0x2c
    NiPoint3 TargetLastSeenLocation;   // 0x30
    NiPoint3 TargetLastVisibleLocation;   // 0x3c
    AITimeStamp fTargetLastSeenTimeStamp;   // 0x48
    AITimeStamp fTargetLastDetectedTimeStamp;   // 0x4c
    AITimeStamp fTargetLastObstructedTimeStamp;   // 0x50
    float fTargetVisibility;   // 0x54
    AITimeStamp fLastAttackTimeStamp;   // 0x58
    AITimeStamp fLastAttackedTimeStamp;   // 0x5c
    AITimeStamp fLastDamagedTimeStamp;   // 0x60
    AITimeStamp fLastIncapacitatedTimeStamp;   // 0x64
    AITimeStamp fPathStartedTimeStamp;   // 0x68
    bool bInitializing;   // 0x6c
    bool bFleeing;   // 0x6d
    unsigned char cStartingConfidence;   // 0x6e
    unsigned char cCurrentConfidence;   // 0x6f
    float fThreatRatio;   // 0x70
    float fConfidenceModifier;   // 0x74
    float fContinuousDamageTaken;   // 0x78
    float fThreatScore;   // 0x7c
    BSTArray<NiPointer<CombatThreat>,BSTArrayHeapAllocator> AnticipatedThreatArray;   // 0x80
    BSTArray<UnreachableLocation,BSTArrayHeapAllocator> UnreachableLocations;   // 0x98
    AITimer ThreatRatioUpdateTimer;   // 0xb0
    AITimer ThreatUpdateTimer;   // 0xb8

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ChangeProcessLevel(int, int);
    void ReloadingWeapon(TESObjectWEAP *, bool);
    void PerformedMeleeAttack(Actor *);
    void PreActivateReference(TESObjectREFR *);
    bool QTargetDetected() const;
    bool QTargetSuspected() const;
    bool QTargetInvestigated() const;
    bool QTargetUnknown() const;
    int QTargetLOSLocation() const;
    const NiPoint3 &QTargetLastSeenLocation() const;
    const NiPoint3 &QTargetLastVisibleLocation() const;
    AITimeStamp GetLastAttackTimeStamp();
    const BSTArray<NiPointer<CombatThreat>,BSTArrayHeapAllocator> *QAnticipatedThreatArray() const;
    void AddUnreachableLocation(const BGSWorldLocation &);
    bool IsLocationUnreachable(const BGSWorldLocation &, float);
    bool BoostConfidence();
    float GetContinuousDamageTaken() const;
    bool QFleeing() const;
    bool IsHiding() const;
    bool IsTargetUnreachable(Actor *) const;
    const BGSWorldLocation &GetUnreachableTargetLocation(Actor *) const;
    float GetUnreachableTargetTime(Actor *) const;
    const CombatUnreachableTarget &QUnreachableTarget(unsigned int) const;
    void RemoveUnreachableTarget(unsigned int);
    void AddUnreachableTarget(Actor *, const BGSWorldLocation &, float);
    void AddUnreachableTarget(const BGSWorldLocation &, float);
    void SetUnreachableTarget(Actor *, const BGSWorldLocation &, float);
    void SaveGame(BGSSaveFormBuffer *) const;
};   // 0xc0
