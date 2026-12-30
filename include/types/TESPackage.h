// TESPackage: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "TESForm.h"
#include "shared/TESCondition.h"
#include "types/PACKAGE_DATA.h"
#include "types/PackageEventAction.h"
#include "types/PackageSchedule.h"

class Actor;
class BGSIdleCollection;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class NiPoint3;
class PackageLocation;
class PackageTarget;
class TESCombatStyle;
class TESCustomPackageData;
class TESFile;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;
class TESPackageData;
class TESQuest;
class TESTopic;
class TESTopicInfo;
class TESUseWeaponPackageData;
class TESWorldSpace;

class GuardPackageData;
class PackageSchedule;
class TESCondition;
class TESEscortPackageData;
class TESFollowPackageData;
class TESPatrolPackageData;
class TESPackage : public TESForm
{
public:
    virtual ~TESPackage();
    virtual bool IsActorAtLocation(Actor *, bool, float, bool);
    virtual bool IsActorAtSecondLocation(Actor *, Actor *, bool, float, bool);
    virtual bool IsActorAtRefTarget(Actor *, int);
    virtual bool IsTargetAtLocation(Actor *, int);
    virtual bool IsPackageOwner(Actor *);
    static TESPackage *CreatePackage(int);
    void SetUseMaxSpeed(bool);
    void SetWaiting(bool);
    void CopyAllFlags(TESPackage *);
    bool GetUnlockDoorsAtEnd();
    bool GetOncePerDay();
    bool GetIsCreated() const;
    void SetIsCreated(bool);
    bool GetLoadIntoFurniture() const;
    void SetFlyProceduralFastTravelLand(bool);
    bool IsScriptPackage();
    bool IsNeverToRun();
    void SetNeverRun(TESObjectREFR *, bool);
    int GetPackType() const;
    PackageLocation *GetPackageLocation() const;
    PackageLocation *GetPackageSecondLocation();
    PackageLocation *GetPackageSearchLocation();
    PackageTarget *GetPackageTarget();
    const TESTopic *GetDialogueTopic() const;
    bool GetDialogueNoHeadtrack();
    bool GetDialogueDoNotControlTarget() const;
    bool GetDialogueSpeakerWalkTalk();
    bool GetAcquireRadius(Actor *, float &);
    void SetPackType(int);
    void SetPackageLocation(const PackageLocation *);
    void SetPackageSecondLocation(PackageLocation *);
    void SetPackageTarget(PackageTarget *);
    void SetDialogueTopic(TESTopic *);
    void SetDialogueNoHeadTrack(bool);
    void SetDialogueFOV(float);
    TESTopicInfo *GetOnChangeTopicInfo(TESObjectREFR *) const;
    int QInterruptOverrideType() const;
    void SetMaxSpeed(int);
    virtual void InitializeData();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();
    TESUseWeaponPackageData *GetOrCreateUseWeaponPackageData();
    TESCustomPackageData *GetCustomPackageData() const;
    TESObjectREFR *ComputeInitialTarget(Actor *);
    TESWorldSpace *GetLocationWorld(Actor *);
    TESObjectCELL *GetLocationCell(Actor *);
    const NiPoint3 GetLocationCoord(Actor *);
    unsigned int GetLocationRadius(Actor *);
    TESObjectREFR *GetLocationReference(Actor *);
    TESWorldSpace *GetSecondLocationWorld(Actor *);
    TESObjectCELL *GetSecondLocationCell(Actor *);
    const NiPoint3 GetSecondLocationCoord(Actor *);
    TESObjectREFR *GetSecondLocationReference(Actor *);
    TESObjectCELL *GetSearchLocationCell(Actor *);
    const NiPoint3 GetSearchLocationCoord(Actor *);
    unsigned int GetSearchLocationRadius(Actor *);
    bool IsTargetAtSecondLocation(Actor *, float);
    int GetInitialTargetCount();
    bool IsInterruptPackage();
    int GetProcedureType() const;
    void CalculateProcedureType(TESObjectREFR *);
    TESObjectREFR *GetEscortTargetForPackage(Actor *, bool);
    int GetEscortFollowDistance();
    static bool EvaluateEscortReference(TESObjectREFR *, __int64);
    bool GetShouldReserveTarget() const;
    bool IsTargetAnActor(Actor *);
    bool IsitDayofTheWeek(bool);
    virtual void SaveGame(BGSSaveFormBuffer *);
    virtual void LoadGame(BGSLoadFormBuffer *);
    unsigned int DecRefCount();
    virtual unsigned int GetRefCount() const;
    bool QualifyAsCurrentPackage(Actor *);
    void InitializeChosenPackage(Actor *);
    static bool FormMatchesPackageObjectType(TESForm *, int);
    static int GetObjectTypeFromForm(TESForm *);
    virtual const char *GetObjectTypeName() const;
    float GetPackageRadiusActorToLocation(Actor *, bool);
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
    void RebuildProcedureTypeIfNecessary(TESObjectREFR *);
    unsigned int GetSecondLocationRadius();

    PACKAGE_DATA PackData;   // 0x20
    TESPackageData *pPackData;   // 0x30
    PackageLocation *pPackLoc;   // 0x38
    PackageTarget *pPackTarg;   // 0x40
    BGSIdleCollection *pIdleCollection;   // 0x48
    PackageSchedule packSched;   // 0x50
    TESCondition packConditions;   // 0x60
    TESCombatStyle *pCombatStyle;   // 0x68
    TESQuest *pOwnerQuest;   // 0x70
    PackageEventAction OnBegin;   // 0x78
    PackageEventAction OnEnd;   // 0x90
    PackageEventAction OnChange;   // 0xa8
    int ePROCEDURE_TYPE;   // 0xc0
    unsigned int uiRefCount;   // 0xc4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void SetAlwaysSneak(bool);
    void SetAllowsSwim(bool);
    void SetCombatAlert(bool);
    void SetDrawWeaponFlag(bool);
    void SetForceUnequipWeapon(bool);
    void SetWearSleepOutfit(bool);
    bool GetMustReachLocation() const;
    bool GetMustComplete() const;
    void SetDefensive(bool);
    bool GetWaiting() const;
    void SetAllowFalls(bool);
    void SetContinueDuringCombat(bool);
    void SetGuardWarnBehavior(bool);
    bool GetDialogueWait() const;
    bool QIgnoreCombat() const;
    void SetIgnoreCombat(bool);
    void SetFOEnableHellosToPlayer(bool);
    void SetFOEnableRandomConversations(bool);
    void SetFOEnableObserveCombatBehavior(bool);
    void SetFOEnableGreetCorpseBehavior(bool);
    void SetFOEnableReactionToPlayerActions(bool);
    void SetFOEnableFriendlyFireComments(bool);
    void SetFOEnableAggroRadiusBehavior(bool);
    void SetFOEnableIdleChatterBehavior(bool);
    void SetFOEnableAvoidRadiationBehavior(bool);
    void SetFOEnableWorldInteractions(bool);
    void SetFOEnableIdleChatterOffforScene(bool);
    bool GetUnlockDoorsAtStart();
    void SetUnlockDoorsAtStart(bool);
    void SetUnlockDoorsAtEnd(bool);
    void SetOncePerDay(bool);
    void SetLoadIntoFurniture(bool);
    bool GuardGetTargetIsLinkedRef();
    bool SandboxGetLocationIsLinkedRef() const;
    void SandboxSetLocationIsLinkedRef(bool);
    void SandboxSetAllowEating(bool);
    void SandboxSetAllowSleeping(bool);
    void SandboxSetAllowConversation(bool);
    void SandboxSetAllowIdleMarkers(bool);
    void SandboxSetAllowFurniture(bool);
    void SandboxSetAllowWandering(bool);
    bool FlyGetUseHeightOffset();
    void SetFlyProceduralCrashLand(bool);
    void SetScriptPackage(bool);
    PackageSchedule *GetPackageSchedule();
    TESCondition *GetPackageConditions();
    const TESCondition &QPackageConditionsConst() const;
    float GetDialogueFOV();
    void SetPackageSchedule(PackageSchedule *);
    void SetPackageConditions(TESCondition *);
    void SetPackageIdles(BGSIdleCollection *);
    void SetDialogueDoNotControlTarget(bool);
    void SetDialogueSayToFlag(bool);
    TESTopicInfo *GetOnBeginTopicInfo(TESObjectREFR *) const;
    TESTopicInfo *GetOnEndTopicInfo(TESObjectREFR *) const;
    void SetCombatStyle(TESCombatStyle *);
    void SetOwnerQuest(TESQuest *);
    void SetInterruptOverrideType(int);
    int QMaxSpeed() const;
    bool IsReadyToRun(Actor *) const;
    TESPatrolPackageData *GetOrCreatePatrolPackageData();
    TESEscortPackageData *GetOrCreateEscortPackageData();
    unsigned int GetLocationBoundingRadius(Actor *);
    const TESUseWeaponPackageData *GetUseWeaponPackageData() const;
    const TESPatrolPackageData *GetPatrolPackageData() const;
    const TESFollowPackageData *GetFollowPackageData() const;
    const GuardPackageData *GetGuardPackageData() const;
    const TESEscortPackageData *GetEscortPackageData() const;
    static int ComparePackageSchedules(TESPackage *, TESPackage *);
    float GetPackageRadiusTargetToLocation(Actor *, bool);
    bool GetUsePrefSpeed() const;
    bool GetWearSleepOutfit() const;
};   // 0xc8
