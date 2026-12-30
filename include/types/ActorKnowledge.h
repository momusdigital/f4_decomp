// ActorKnowledge: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiRefObject.h"

class AITimeStamp;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class DetectionListener;
class DetectionState;

class ActorKnowledge : public NiRefObject
{
public:
    virtual ~ActorKnowledge();
    float GetDamagePerSecond();
    void AddDetectionListener(DetectionListener *, int);
    void RemoveDetectionListener(DetectionListener *);
    DetectionState *RequestDetectionState(int);
    AITimeStamp QDetectionQueuedTimeStamp();
    static void UpdateQueuedDetectionListeners();
    void UpdateDetectionState(DetectionState *);
    void SetDetectionState(DetectionState *);
    void ClearDetectionState();
    bool QFlag(int) const;
    void SaveGame(BGSSaveFormBuffer *);
    void InitLoadGame(BGSLoadFormBuffer *);
    void ForceAddDetectionListener(DetectionListener *);
    void UpdateDetectionListeners();
    int CalculateFightReaction();
    float CalculateDamagePerSecond();

    __declspec(align(4)) uint8_t hOwner[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x10
    __declspec(align(4)) uint8_t hTarget[0x4];   // BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >, 0x14
    int eFactionFightReaction;   // 0x18
    AITimeStamp fShouldAttackTargetTimeStamp;   // 0x1c
    float fDamagePerSecond;   // 0x20
    NiPointer<DetectionState> spDetectionState;   // 0x28
    BSTArray<NiPointer<DetectionListener>,BSTArrayHeapAllocator> ListenerArray;   // 0x30
    int iFlags;   // 0x48
    AITimeStamp fDetectionQueuedTimeStamp;   // 0x4c
    BSSpinLock Lock;   // 0x50

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool CheckUpdateDetectionState() const;
    void SetFlag(int, bool);
    void LoadGame(BGSLoadFormBuffer *);
    void QueueDetectionRequest(AITimeStamp);
    void QueueDetectionRequest(int);
    static void QueueDetectionListenerUpdate(ActorKnowledge *);
};   // 0x58
