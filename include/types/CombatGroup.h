// CombatGroup: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "shared/CombatMember.h"
#include "types/BGSWorldLocation.h"
#include "types/CombatTarget.h"

class AITimeStamp;
class Actor;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BGSWorldLocation;
class BSPathingAvoidNodeArray;
class CombatBlackboard;
class CombatCluster;
class CombatGroupDetectionListener;
class CombatMember;
struct CombatSearchDoor;
class CombatSearchLocation;
class CombatTarget;
class DetectionState;
class NiPoint3;
class TESObjectREFR;

class CombatGroup
{
public:
    void Update();
    bool AddTarget(Actor *);
    bool CopyTarget(const CombatTarget &);
    void RemoveTarget(unsigned int);
    void RemoveTarget(Actor *);
    bool IsTarget(Actor *) const;
    bool CanAddTarget(Actor *) const;
    bool CheckSplitGroupForTarget(Actor &);
    void CopyTargets(CombatGroup *);
    bool AddMember(Actor *);
    bool CopyMember(const CombatMember &);
    void RemoveMember(unsigned int);
    void RemoveMember(Actor *);
    bool IsMember(Actor *) const;
    bool CanAddMember(Actor *) const;
    void StopCombat();
    void RemoveAllMembers();
    bool IsEmpty() const;
    unsigned int GetMemberCount() const;
    unsigned int GetTargetCount() const;
    void DecrementAttackerCount(Actor *);
    static bool MergeGroups(CombatGroup *, CombatGroup *);
    static bool CanMergeGroups(CombatGroup *, CombatGroup *);
    int UpdateDetection(Actor *, Actor *, const DetectionState *);
    int GetTargetDetectionLevel(Actor *) const;
    bool GetTargetDetectionData(Actor *, int &, AITimeStamp &, bool &, bool &, bool &, bool &, bool &) const;
    bool GetTargetLost(Actor *) const;
    bool GetTargetKnown(Actor *) const;
    bool GetTargetSuspected(Actor *) const;
    float GetTargetLastKnownTime(Actor *) const;
    float GetTargetLastAttackTime(Actor *) const;
    float GetTargetLastSuspectedTime(Actor *) const;
    float GetTargetStealthPoints(Actor *) const;
    bool GetTargetHostile(Actor *) const;
    bool GetTargetObserved(Actor *) const;
    AITimeStamp GetTargetLastDetectedTimeStamp(Actor *) const;
    bool GetTargetLastDetectedLocation(Actor *, BGSWorldLocation &, float) const;
    bool GetTargetLastKnownLocation(Actor *, BGSWorldLocation &, float) const;
    bool GetTargetLastVisibleLocation(Actor *, BGSWorldLocation &, float) const;
    bool GetTargetLastAttackLocation(Actor *, BGSWorldLocation &, float) const;
    bool GetTargetLastSuspectedLocation(Actor *, BGSWorldLocation &, float) const;
    bool GetTargetLastDetectedEventLocation(Actor &, BGSWorldLocation &, float) const;
    bool IsTargetLocationSuspected(Actor &) const;
    void BuildTargetLastSeenLocationArray(BSTArray<NiPoint3,BSTArrayHeapAllocator> &, float, Actor *) const;
    int GetMaxTargetDetectionLevel() const;
    void NotifyMemberAttacked(Actor *, Actor *);
    void NotifyMemberKilled(Actor *, Actor *);
    BSPathingAvoidNodeArray *CreateMovementAvoidNodeArray(Actor *, const NiPoint3 &, float, BSPathingAvoidNodeArray *, Actor *) const;
    BSPathingAvoidNodeArray *CreateFlankingAvoidNodeArray(Actor *, const NiPoint3 &, float, BSPathingAvoidNodeArray *) const;
    Actor *FindTargetNearLocation(const BGSWorldLocation &, float, bool) const;
    Actor *FindMemberNearLocation(const BGSWorldLocation &, float, Actor *) const;
    Actor *FindMemberNearActor(Actor *, float) const;
    Actor *FindClosestTargetToLocation(const BGSWorldLocation &, Actor *, bool) const;
    Actor *FindClosestMemberToLocation(const BGSWorldLocation &, Actor *, float) const;
    Actor *FindRandomMember(Actor *) const;
    bool CheckMemberTargetIntersection() const;
    float ComputeTotalBoundingSphere(NiPoint3 &) const;
    void ComputeMemberBoundingBox(NiPoint3 *, bool) const;
    void ComputeTargetBoundingBox(NiPoint3 *, bool) const;
    float ComputeMemberHealthPercentage() const;
    bool IsPointInMemberAimCone(const NiPoint3 &, float) const;
    const CombatCluster *GetMemberCluster(Actor &) const;
    bool CheckTargetValid(Actor *) const;
    Actor *IsInCombatWithGuard() const;
    bool IsFleeing() const;
    const CombatTarget *GetCombatTargetForActor(Actor *) const;
    CombatTarget *GetCombatTargetForActor(Actor *);
    void UpdateSearch();
    void UpdateSearchLocations();
    void StartSearch();
    void ComputeSearchArea();
    bool UpdateSearchArea();
    const BGSWorldLocation &GetSearchCenter() const;
    void BuildSearchTeleportDoorArray();
    void ClearSearch();
    void SetSearchingMember(Actor *);
    bool IsSearching() const;
    bool FindSearchLocation(Actor *, unsigned int, CombatSearchLocation &, float, float) const;
    void InvestigatedSearchLocation(const BGSWorldLocation &);
    void AddSearchLocation(Actor *, const BGSWorldLocation &, int, float, float);
    TESObjectREFR *FindSearchDoor(Actor *, float) const;
    void AddSearchDoor(TESObjectREFR *);
    void UpdateClusters();
    void UpdateCombatStrength();
    float GetMemberTotalHealth();
    float GetTargetWeightedDPS();
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void CalculateDetectionLevel(CombatTarget *) const;
    void AddDetectionListenerForMember(Actor *) const;
    const CombatMember *GetCombatMemberForActor(Actor *) const;
    CombatMember *GetCombatMemberForActor(Actor *);
    bool CheckRemoveCombatTarget(CombatTarget *) const;
    bool IsTargetValid(Actor *) const;
    void UpdateCounts();
    void UpdateAttackerCounts();
    void UpdateTargets();
    void UpdateMembers();
    void UpdateStealthPoints();

    unsigned int uiGroupID;   // 0x0
    unsigned int uiGroupNum;   // 0x4
    BSTArray<CombatTarget,BSTArrayHeapAllocator> TargetArray;   // 0x8
    BSTArray<CombatMember,BSTArrayHeapAllocator> MemberArray;   // 0x20
    NiPointer<CombatGroupDetectionListener> spDetectionListener;   // 0x38
    BSTArray<NiPointer<CombatCluster>,BSTArrayHeapAllocator> ClusterArray;   // 0x40
    AITimer CombatStrengthTimer;   // 0x58
    AITimer UpdateTimer;   // 0x60
    AITimer CombatMusicUpdateTimer;   // 0x68
    AITimer StealthPointUpdateTimer;   // 0x70
    CombatBlackboard *pCombatBlackboard;   // 0x78
    float fMemberTotalHealth;   // 0x80
    float fMemberWeightedDPS;   // 0x84
    float fMemberCombatStrength;   // 0x88
    float fTargetTotalHealth;   // 0x8c
    float fTargetWeightedDPS;   // 0x90
    float fTargetCombatStrength;   // 0x94
    unsigned int uiSearchCount;   // 0x98
    __declspec(align(8)) uint8_t spPathingLOSGridMap[0x8];   // BSTSmartPointer<BSPathingLOSGridMap,BSTSmartPointerIntrusiveRefCount>, 0xa0
    AITimer SearchUpdateTimer;   // 0xa8
    AITimer SearchAreaUpdateTimer;   // 0xb0
    AITimeStamp fSearchStartedTimeStamp;   // 0xb8
    __declspec(align(4)) uint8_t hSearchingMember[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0xbc
    BGSWorldLocation SearchCenter;   // 0xc0
    float fSearchRadius;   // 0xd8
    BSTArray<CombatSearchLocation,BSTArrayHeapAllocator> SearchLocations;   // 0xe0
    BSTArray<CombatSearchDoor,BSTArrayHeapAllocator> SearchTeleportDoors;   // 0xf8
    unsigned int uiInitializedMemberCount;   // 0x110
    unsigned int uiFleeingMemberCount;   // 0x114
    unsigned int uiNonFleeingMemberCount;   // 0x118
    char cCombatMusicState;   // 0x11c
    BSReadWriteLock Lock;   // 0x120

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void FillTargetArray(void *) const;
    bool IsLoaded() const;
    CombatBlackboard *QCombatBlackboard() const;
    void IncrementAttackerCount(Actor *);
    bool GetTargetIdentified(Actor *) const;
    bool GetTargetLastSeenLocation(unsigned int, BGSWorldLocation &, float) const;
    bool GetTargetLastSeenLocation(Actor *, BGSWorldLocation &, float) const;
    Actor *FindMemberFightingActor(Actor *, Actor *) const;
    Actor *FindMemberEngagingActor(Actor *, Actor *) const;
    float ComputeMemberBoundingSphere(NiPoint3 &) const;
    float ComputeTargetBoundingSphere(NiPoint3 &) const;
    bool IsPointInMemberViewCone(const NiPoint3 &, float) const;
    bool IsPointInMemberHeadingCone(const NiPoint3 &, float) const;
    bool IsActorInCombatWithGroup(Actor &);
    void ChangeGuardCombatToAlarm() const;
    CombatSearchDoor *GetCombatSearchDoor(TESObjectREFR *);
    void InvestigatedSearchDoor(TESObjectREFR *);
    void FailedToInvestigateSearchDoor(TESObjectREFR *);
    void ReserveSearchDoor(TESObjectREFR *);
    void UnreserveSearchDoor(TESObjectREFR *);
    bool GetCombatGroupIsAggressor() const;
    float GetMemberCombatStrength();
    float GetTargetCombatStrength();
    void ChangeMemberProcessLevel(Actor *, int, int) const;
    void AddDetectionListenerForTarget(Actor *) const;
};   // 0x128
