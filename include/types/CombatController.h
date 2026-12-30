// CombatController: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimer.h"
#include "Actor.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "shared/CombatViewController.h"
#include "types/CombatEventSource.h"

class Actor;
class ActorStance;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSWorldLocation;
class BSFixedString;
class BSPathingSolution;
class CombatAimController;
class CombatArea;
class CombatBehaviorController;
class CombatBehaviorTree;
class CombatBlackboard;
class CombatGroup;
class CombatInventory;
class CombatObject;
class CombatPath;
class CombatPathStartedEvent;
class CombatPathStateChangeEvent;
class CombatPathingRequest;
class CombatState;
class CombatTargetSelector;
class CombatViewController;
class EffectItem;
class IAIWorldLocation;
class NiPoint3;
class Projectile;
class TESBoundObject;
class TESCombatStyle;
class TESObjectREFR;
class TESPackage;

class AITimeStamp;
class TESForm;
class CombatController : public CombatEventSource
{
public:
    bool CheckShouldUpdate();
    void Update();
    void UpdateLow();
    void ChangeProcessLevel(int, int);
    void TakeHit(Actor *, EffectItem *);
    void AttackedBy(Actor *);
    void Disarmed(Actor *);
    void FiredProjectile(Projectile *);
    void PerformedMeleeAttack(Actor *);
    void DamagedByAttacker(Actor *, float);
    void ActivatedReference(TESObjectREFR *, TESBoundObject *, int, bool);
    void AddTarget(Actor *);
    void RemoveTarget(Actor *);
    bool IsActoraCombatTarget(Actor *) const;
    bool CheckValidTarget(TESObjectREFR &) const;
    void FirstUpdate();
    bool IsFleeing() const;
    bool IsSearching() const;
    bool ShouldStopCombat();
    CombatState *GetCombatState() const;
    CombatGroup *GetCombatGroup() const;
    void SetTarget(Actor *);
    bool CanChangeTarget() const;
    void UpdateTarget();
    void AddTargetSelector(CombatTargetSelector *);
    void SetDefaultTargetSelector(CombatTargetSelector *);
    void UpdateCurrentCombatStyle();
    void UpdatePackageData(TESPackage *);
    void ForceStance(int);
    void ClearStance();
    bool UpdateStance();
    void ProcessEvent(const CombatPathStartedEvent &);
    void ProcessEvent(const CombatPathStateChangeEvent &);
    void SetInventoryDirty(bool);
    void SaveGame(BGSSaveFormBuffer *) const;
    void LoadGame(BGSLoadFormBuffer *);
    void InitLoadGame(BGSLoadFormBuffer *);
    void UnPauseCombat();
    void ShutdownCombat();
    void SetInactive(bool);
    void AddAimController(CombatAimController *);
    bool GetAimLocation(unsigned int, NiPoint3 &) const;
    bool GetAimLocation(NiPoint3 &) const;
    bool CheckAim(const ActorStance &, const NiPoint3 &, const NiPoint3 &) const;
    bool CheckAim(const NiPoint3 &, const NiPoint3 &) const;
    bool CheckAim(const ActorStance &, const NiPoint3 &) const;
    bool CheckAim(const NiPoint3 &) const;
    bool CheckLOS(const ActorStance &, const NiPoint3 &, const NiPoint3 &) const;
    bool CheckLOS(const ActorStance &, const NiPoint3 &) const;
    void AddViewController(CombatViewController *);
    bool CheckCombatArea(Actor *) const;
    void StartHoldPosition(TESPackage *, const IAIWorldLocation *, const IAIWorldLocation *, const IAIWorldLocation *);
    void AddDebugCombatArea(TESObjectREFR *, const BGSWorldLocation &, float);
    void AddCombatObject(CombatObject *);
    bool CheckMovement(const BSPathingSolution &) const;
    bool CheckMovement(const BGSWorldLocation &, float) const;
    bool CheckMovement(const NiPoint3 &, float) const;
    bool CheckTargetReachable(float) const;
    bool IsTargetReachable(float) const;
    bool SetupPath(CombatPath *) const;
    bool SetupPathingRequest(CombatPathingRequest *) const;
    bool ChooseBestMovementDirection(const NiPoint3 &, const NiPoint3 &, float) const;
    void CacheActorHandles();
    void UnCacheActorHandles();
    const CombatBehaviorTree *GetBehaviorTree(const BSFixedString &) const;
    void SetBehaviorTree(const BSFixedString &, const CombatBehaviorTree *);
    void ClearBehaviorTree(const BSFixedString &);
    void StartBehaviorController();
    void UpdateAimControllers();
    void UpdateActiveAimController();
    void UpdateAimLocation();
    void UpdateViewControllers();
    void UpdateActiveViewController();
    void UpdateCombatArea();
    void UpdateActiveCombatArea();
    void AddCombatArea(CombatArea *);

    CombatGroup *pCombatGroup;   // 0x40
    CombatState *pCombatState;   // 0x48
    CombatInventory *pCombatInventory;   // 0x50
    CombatBlackboard *pCombatBlackboard;   // 0x58
    CombatBehaviorController *pBehaviorController;   // 0x60
    __declspec(align(4)) uint8_t hAttacker[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x68
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x6c
    __declspec(align(4)) uint8_t hLastTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x70
    int eCurrentStance;   // 0x74
    int eDesiredStance;   // 0x78
    TESCombatStyle *pCurrentCombatStyle;   // 0x80
    AITimer UpdateTimer;   // 0x88
    float fLowMovementDelta;   // 0x90
    BSTArray<CombatAimController *,BSTArrayHeapAllocator> AimControllerArray;   // 0x98
    CombatAimController *pActiveAimController;   // 0xb0
    CombatAimController *pCurrentAimController;   // 0xb8
    BSTArray<CombatViewController *,BSTArrayHeapAllocator> ViewControllerArray;   // 0xc0
    CombatViewController *pActiveViewController;   // 0xd8
    BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator> CombatAreaArray;   // 0xe0
    CombatArea *pActiveCombatArea;   // 0xf8
    BSTArray<CombatTargetSelector *,BSTArrayHeapAllocator> TargetSelectorArray;   // 0x100
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;   // 0x118
    CombatTargetSelector *pActiveTargetSelector;   // 0x120
    BSTArray<NiPointer<CombatObject>,BSTArrayHeapAllocator> CombatObjectArray;   // 0x128
    __declspec(align(8)) uint8_t BehaviorTreeMap[0x30];   // BSTHashMap<BSFixedString,CombatBehaviorTree const *,BSTDefaultScatterTable>, 0x140
    unsigned int uiCacheCount;   // 0x170
    NiPointer<Actor> spCachedAttacker;   // 0x178
    NiPointer<Actor> spCachedTarget;   // 0x180
    bool bFirstUpdate;   // 0x188
    bool bStopCombat;   // 0x189
    bool bStoppingCombat;   // 0x18a
    bool bPaused;   // 0x18b
    bool bInactive;   // 0x18c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void TargetChanged();
    static bool ToggleCombatAI();
    bool IsFighting() const;
    CombatInventory *QCombatInventory() const;
    CombatBlackboard *QCombatBlackboard() const;
    CombatBehaviorController *QCombatBehaviorController() const;
    void RemoveTargetSelector(CombatTargetSelector *);
    int QStance() const;
    bool ChangeStance(int);
    void FinishLoadGame(BGSLoadFormBuffer *);
    void PauseCombat();
    bool QInactive() const;
    AITimeStamp QCombatStartTimeStamp() const;
    void RemoveAimController(CombatAimController *);
    CombatAimController *QActiveAimController() const;
    void RemoveViewController(CombatViewController *);
    bool GetViewLocation(NiPoint3 &) const;
    void ForceUpdateCombatArea();
    void StopHoldPosition(TESPackage *);
    void RemoveCombatObject(CombatObject *);
    float QLowMovementDelta() const;
    void RemoveCombatArea(unsigned int);
    void RemoveCombatArea(TESForm *, unsigned int);
};   // 0x190
