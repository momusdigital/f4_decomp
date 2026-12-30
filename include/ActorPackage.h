// ActorPackage.h: ActorPackage (game/ai/actorpackage.h, class, 0x30)
// Prep wave, 6 Dec 2026: written from the PC_PDB_2019 facts (credit: mathisto, with the 1.10.155 names). The compiler's own
// layout of this header (VS2012, /d1reportSingleClassLayout) equals the PDB field by field: every offset and the size.
// The verified sources that declared it privately agree with it. Flag-only under Q5: a private copy stays accepted
// (counted as Q5 debt); including this header is preferred. Data members only: static members and methods are left
// out (call a method you need through its FUN_<address> name).
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSPointerHandle.h"

class ActorPackageData;
class TESObjectREFR;
class TESPackage;

class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class IProcedureTreeExecState;
class BGSPackageFlagOverrides;
class BGSProcedureCleanUpContext;
class ActorPackage
{
public:
    BSSpinLock PackageLock;   // 0x0
    TESPackage* pPackage;   // 0x8
    ActorPackageData* pData;   // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;   // 0x18
    int iCurrentProcedureIndex;   // 0x1c
    float fPackageStartTime;   // 0x20
    unsigned int iModifiedPackageFlag;   // 0x24
    unsigned short iModifiedInterruptFlag;   // 0x28
    unsigned char ucActorPackageFlags;   // 0x2a
    unsigned char ucPreferredSpeed;   // 0x2b

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Clear(Actor &);
    void NullOut();
    void InitFromPackage(TESPackage *, TESObjectREFR *, Actor &);
    const TESPackage *GetTESPackage() const;
    TESPackage *GetTESPackage();
    void ReplaceInstanceData(ActorPackageData *);
    IProcedureTreeExecState *GetProcedureExecState() const;
    void SetProcedureExecState(IProcedureTreeExecState &);
    void SaveGame(BGSSaveFormBuffer *);
    void FinishLoadGame(BGSLoadFormBuffer *);
    void Revert(BGSLoadFormBuffer *);
    void SetUseMaxSpeed(bool);
    void ResetFlagsFromBasePackage();
    bool GetFlag(int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void StealInstanceData();
    void ClearProcedureExecState();
    void LoadGame(BGSLoadFormBuffer *);
    void InitLoadGame(BGSLoadFormBuffer *);
    unsigned char QPreferredSpeed() const;
    bool GetUsePrefSpeed() const;
    bool GetAlwaysSneak() const;
    bool GetAllowsSwim() const;
    bool GetServicesEnabled() const;
    bool GetForceUnequipWeapon() const;
    bool GetFOEnableHellosToPlayer() const;
    bool GetFOEnableRandomConversations() const;
    bool GetFOEnableObserveCombatBehavior() const;
    bool GetFOEnableGreetCorpseBehavior() const;
    bool GetFOEnableReactionToPlayerActions() const;
    bool GetFOEnableFriendlyFireComments() const;
    bool GetFOEnableAggroRadiusBehavior() const;
    bool GetFOEnableIdleChatterBehavior() const;
    bool GetFOEnableAvoidRadiationBehavior() const;
    bool GetFOEnableWorldInteractions() const;
    bool GetFOEnableIdleChatterOffforScene() const;
    void SetFOEnableHellosToPlayer(bool);
    void SetFOEnableObserveCombatBehavior(bool);
    void SetFOEnableGreetCorpseBehavior(bool);
    void SetFOEnableReactionToPlayerActions(bool);
    void SetFOEnableFriendlyFireComments(bool);
    void SetFOEnableAggroRadiusBehavior(bool);
    void SetFOEnableAvoidRadiationBehavior(bool);
    void SetFOEnableWorldInteractions(bool);
    void ApplyFlagOverrides(const BGSPackageFlagOverrides *);
    void SetPackage(IProcedureTreeExecState *, BGSProcedureCleanUpContext &, TESPackage &);
    void ClearPackage(IProcedureTreeExecState *, BGSProcedureCleanUpContext &);
    void SetPackageData(ActorPackageData *);
};
