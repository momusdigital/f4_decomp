// DetectionManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

class AITimeStamp;
class Actor;
class ActorKnowledge;
class BSShadowLight;
class DetectionState;
class NiPoint3;

class DetectionManager
{
public:
    void RunDetection(ActorKnowledge *);
    void RunDetection();
    void Clear();
    bool CheckLightVisibility(BSShadowLight *, Actor *, const NiPoint3 &);
    bool CanRunDetection(Actor &, Actor &) const;
    void QueueDetectionRequest(ActorKnowledge *, AITimeStamp);

    __declspec(align(8)) uint8_t DetectionQueue[0x18];   // BSTPriorityQueue<NiPointer<ActorKnowledge>,ActorKnowledgeCompare,BSTDefaultBinaryHeap>, 0x0
    BSSpinLock DetectionQueueLock;   // 0x18
    BSTArray<NiPointer<DetectionState>,BSTArrayHeapAllocator> UpdatedDetectionStates;   // 0x20
    BSTArray<NiPointer<DetectionState>,BSTArrayHeapAllocator> DetectionStateCache;   // 0x38

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static void Create();
    static void Destroy();
};   // 0x50
