// BSSubBehaviorGraphSingletonData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "shared/IOTask.h"
#include "shared/SubgraphIdentifier.h"
#include "types/SharedBehaviorGraphData.h"

class BSSubBehaviorGraphSingletonData : public IOTask
{
public:
    virtual ~BSSubBehaviorGraphSingletonData();
    virtual void Cancel(int, void *);
    void OnLoadFinished();
    virtual void Run();
    virtual void Finish();

    SharedBehaviorGraphData SharedData;   // 0x40
    __declspec(align(8)) uint8_t spSubBehaviorHandles[0x8];   // NiPointer<`anonymous namespace'::QueuedSubBehaviorHandles>, 0x158
    BSTArray<BSFixedString,BSTArrayHeapAllocator> LoadedBehaviorFileA;   // 0x160
    BSTArray<BSFixedString,BSTArrayHeapAllocator> AnimationPathA;   // 0x178
    const BSFixedString GraphNameC;   // 0x190
    const SubgraphIdentifier IdentifierC;   // 0x198
    unsigned short usUseCount;   // 0x1a0
    unsigned char ucID;   // 0x1a2
    bool bFinishedLoading;   // 0x1a3
    bool bFoundSubgraphFilenames;   // 0x1a4

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void CancelSingletonDataTask();
};   // 0x1a8
