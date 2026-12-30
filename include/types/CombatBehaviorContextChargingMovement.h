// CombatBehaviorContextChargingMovement: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorEventSink.h"
#include "shared/CombatProblematicTargets.h"
#include "types/CombatBehaviorContextCloseMovement.h"

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatTargetLocation;
class CombatTargetSelectorPreferred;

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement, public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatActorHitEvent const >, public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,CombatMeleeAttackEvent const >
{
public:
    void Enter();
    void Update();
    void ProcessEvent(const CombatMeleeAttackEvent &);
    void ProcessEvent(const CombatActorHitEvent &);
    bool CheckMustSprint() const;
    float CalcAllowSprintChance() const;
    float CalcSideswipeChance() const;
    float CalcFlipDynamicObjectChance();
    float CalcAOEAttackChance() const;
    float CalcFlipVeryNearDynamicObjectChance();
    float CalcRelentChance(bool) const;
    bool CheckShouldFlipThrow(bool);
    bool CheckDisengage() const;
    float CalcInitialStompRoarChance() const;
    bool QCanSideswipe() const;
    void ResetDisengageTimer();
    void SetMoveTarget(Actor *);
    bool CheckMoveTarget() const;
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);

    NiPointer<CombatTargetLocation> spChargeTargetLocation;   // 0x18
    __declspec(align(4)) uint8_t hMoveTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x20
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;   // 0x28
    AITimeStamp AllowFlipDynamicObject;   // 0x30
    AITimeStamp AllowRecheckNearDynamicObject;   // 0x34
    AITimeStamp AllowAOEAttack;   // 0x38
    AITimeStamp AllowSideswipe;   // 0x3c
    AITimeStamp AllowChargeRoar;   // 0x40
    AITimeStamp AllowDisengage;   // 0x44
    __declspec(align(4)) uint8_t hDynamicObjectThatTargetIsNear[0x4];   // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >, 0x48
    float fTimeInCloseProximityToTarget;   // 0x4c
    float fTimeNearTargetWithoutHitting;   // 0x50
    bool bKeepTryingToFlipThrow;   // 0x54
    CombatProblematicTargets ProblematicFlipThrowTargets;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetTimeUntilChargeRoarAllowed(float);
    bool QCanStartSideswipe() const;
    void ResetTooLongWithoutHittingTimer();
};   // 0x70
