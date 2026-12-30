// CombatManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"
#include "BSTSingletonSDM.h"
#include "shared/NiTPrimitiveArray.h"

class Actor;
class BGSExplosion;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatBlackboard;
class CombatGroup;
class NiPoint3;

class CombatManager : public BSTSingletonSDM<CombatManager,BSTSingletonSDMOpStaticBuffer>
{
public:
    void InitializeData();
    void ClearData();
    void UpdateMainThread(bool);
    void UpdateLowMovement();
    void AddCombatant(Actor *);
    bool AddCombatant(Actor *, Actor *);
    bool AddGroupMember(Actor *, CombatGroup *);
    void RemoveCombatant(Actor *);
    void StopCombatWithActor(Actor *);
    bool AddMemberToGroup(Actor &, CombatGroup *);
    float GetTargetLostPercentage(Actor *) const;
    float GetStealthPoints(Actor *) const;
    bool GetWanttoHelpGroup(Actor *, Actor *);
    bool GetWantToHelpTarget(Actor *, Actor *);
    bool GetHostileToActorsTargets(Actor *, Actor *);
    void NotifyCombatGroupRemovedMember(CombatGroup *, Actor *);
    bool CheckExplosionAttack(Actor *, BGSExplosion *, const NiPoint3 &, float);
    void UpdateCombatMusic();
    bool ShouldPlayCombatMusic() const;
    void AddLocalActor(Actor *);
    void RemoveLocalActor(Actor *);
    void TargetLocalActor(Actor *, CombatGroup *);
    void UntargetLocalActor(Actor *, CombatGroup *);
    unsigned int FindLocalActorsInRadius(NiPoint3, float, float, Actor *, unsigned int *, unsigned int *, unsigned int *, unsigned int *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void LoadGame(BGSLoadGameBuffer *);
    void FinishLoadGame(BGSLoadGameBuffer *);
    void EndLoadGame();
    void Revert(BGSLoadGameBuffer *);
    CombatGroup *GetCombatGroup(unsigned int);
    CombatGroup *CreateCombatGroup();
    CombatGroup *SplitPlayerCombatGroup(Actor *);

    NiTPrimitiveArray<CombatGroup *> CombatGroups;   // 0x8
    void *pLocalActorTargetingMap;   // BSTHashMap<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,__int64,BSTDefaultScatterTable> *, 0x20
    CombatBlackboard *pCombatBlackboard;   // 0x28
    BSReadWriteLock CombatGroupLock;   // 0x30
    BSReadWriteLock LocalActorLock;   // 0x38
    AITimeStamp fCombatMusicStartedTimeStamp;   // 0x40
    AITimer CombatMusicStopTimer;   // 0x44
    AITimer CombatMusicUpdateTimer;   // 0x4c
    unsigned int uiCombatantCount;   // 0x54
    unsigned int uiNextGroupID;   // 0x58

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Update(bool);
    unsigned int CountCombatants(Actor *) const;
    void AddSpectatorForCombatGroup(Actor *, Actor *);
    void NotifyCombatGroupAddedTarget(CombatGroup *, Actor *);
    void NotifyCombatGroupRemovedTarget(CombatGroup *, Actor *);
    void NotifyCombatGroupAddedMember(CombatGroup *, Actor *);
    bool QCombatMusicStarted() const;
    unsigned int GetCombatGroupCount();
    CombatGroup *GetCombatGroupByIndex(unsigned int);
};   // 0x60
