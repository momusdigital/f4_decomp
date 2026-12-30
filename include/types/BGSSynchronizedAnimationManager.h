// BGSSynchronizedAnimationManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"

class Actor;
struct AnimationDataCleanupEvent;
struct AnimationDataSetupEvent;
class BGSActionData;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class BSFixedString;
class TESObjectREFR;

class BGSSynchronizedAnimationManager : public BSTSingletonSDM<BGSSynchronizedAnimationManager,BSTSingletonSDMOpStaticBuffer>, public BSTEventSink<AnimationDataSetupEvent>, public BSTEventSink<AnimationDataCleanupEvent>
{
public:
    virtual ~BGSSynchronizedAnimationManager();
    bool HasLineOfSight(const NiPointer<TESObjectREFR> &, const NiPointer<TESObjectREFR> &);
    bool InspectAction(BGSActionData &);
    bool EvaluateAction(BGSActionData &, bool &);
    void PostEvaluateAction(BGSActionData &, bool);
    void ProcessesScenes();
    bool IsSynchronizedEvent(TESObjectREFR *, const BSFixedString &);
    bool PlayerSwitchedBehaviorGraphs(Actor &);
    void FlagActorForEarlyExit(Actor &);
    void LoadGame(BGSLoadGameBuffer *);
    void SaveGame(BGSSaveGameBuffer *) const;
    void Revert();

    __declspec(align(8)) uint8_t CurrentSynchAnimA[0x18];   // BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance,BSTSmartPointerIntrusiveRefCount, 0x18
    BSReadWriteLock SynchAnimALock;   // 0x30
    int AtomicSyncLock;   // 0x38
    BSSpinLock InternalsLock;   // 0x3c

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void ClearAllSyncAnimData();
};   // 0x48
