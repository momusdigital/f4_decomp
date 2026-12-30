#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"

#define BSTARRAY_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSTEventSource.h"
#include "MemoryManager.h"
#include "hkbContext.h"
#include "shared/BShkNonTransformController.h"
#include "NiAVObject.h"
#include "hkbGeneratorOutput.h"
#include "shared/BSIRagdollDriver.h"
#include "types/BSBoneLODSetting.h"
#include "types/BSFlattenedBoneRef.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"

class BSActiveGraphIfInactiveEvent;
class BSTransformDeltaEvent;
class hkbEventPayload;
template <class Key, class Value> struct BSTTuple;

// src: PDB 1.10.155
class hkbBehaviorGraph : public hkReferencedObject
{
};

// src: PDB 1.10.155
class hkbCharacter : public hkReferencedObject
{
    // Members preceding the behavior graph are not modeled here.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;

public:
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;

private:
    // The rest of the embedded character is outside the swap operation.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
};



// src: PDB 1.10.155
class BShkbAnimationGraphSwapData
{
public:
    // Q14: The constructor has no unwind cleanup at the allocation site.
    explicit BShkbAnimationGraphSwapData(BSSpinLock& arLock) throw() : rInstanceDataLock(arLock) {}
    ~BShkbAnimationGraphSwapData(); // src: PC_PDB_2019 0x1416f8df0

    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    BSTArray<hkbBehaviorGraph*, BSTArrayHeapAllocator> SubBehaviorA;
    hkRefPtr<hkbBehaviorGraph> spSwapStateMachineClone;
    hkRefPtr<hkbBehaviorGraph> spLocalBehavior;
    BSSpinLock& rInstanceDataLock;
};

// src: PC_PDB_2019
class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent>
{
public:
    struct PushedSpeedContourInfo;
    struct PushediStateInfo;

    hkbCharacter CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    BSTArray<hkRefPtr<hkbEventPayload>, BSTSmallArrayHeapAllocator<8> > LoadedEventPayloadA;
    BSTArray<BSTTuple<int, PushediStateInfo>, BSTSmallArrayHeapAllocator<24> > iStateQueueA;
    BSTArray<PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> > SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void* ProjectHandle;
    void* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
    unsigned __int64 uiHolderID;
    NiAVObject* spSkeletonRoot;
    hkbGeneratorOutput* pOutput;
    hkbGeneratorOutput* pLastOutput;
    BShkbAnimationGraphSwapData* pSwapData;
};

// src: PC_PDB_2019
class BSBehaviorGraphSwapSingleton
{
public:
    bool InitializeGraphSwapData(BShkbAnimationGraph& arAnimationGraph, BSSpinLock& arInstanceDataLock,
                                 const hkbContext& arContext);
};

// src: PC_PDB_2019 0x1416f3700
bool BSBehaviorGraphSwapSingleton::InitializeGraphSwapData(BShkbAnimationGraph& arAnimationGraph,
                                                            BSSpinLock& arInstanceDataLock,
                                                            const hkbContext& arContext)
{
    BShkbAnimationGraphSwapData* swapData = new BShkbAnimationGraphSwapData(arInstanceDataLock);

    hkbBehaviorGraph* rootBehavior = arContext.m_rootBehavior;
    if (!rootBehavior)
        rootBehavior = arContext.m_character->m_behaviorGraph.val();

    bool initialized = false;
    if (swapData)
    {
        if (rootBehavior && !swapData->spLocalBehavior.val())
        {
            swapData->spLocalBehavior = arContext.m_behavior;
            initialized = true;
            arAnimationGraph.pSwapData = swapData;
        }
        else
        {
            delete swapData;
        }
    }
    return initialized;
}
