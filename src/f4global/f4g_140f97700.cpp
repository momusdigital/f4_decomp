#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#define BSTARRAY_SPECIAL_MEMBERS
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

enum IO_TASK_PRIORITY
{
};

namespace BSStringPool { class Entry; }

struct SubgraphHandle
{
    uint64_t ulHandle;
};

struct SubgraphIdentifier
{
    uint64_t ulIdentifier;
};

// The default constructors (they clear the 64-bit value); not bound in the symbol map.
void FUN_1414a5ba0(SubgraphHandle* apHandle);
void FUN_1414a5bd0(SubgraphIdentifier* apIdentifier);

// The block of a small array: bit 31 of the capacity is set while the items sit in the object itself.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (uiCapacity & 0x80000000u) ? static_cast<void*>(&kData) : kData.pHeapBuffer; }

    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // the real inline element storage of a small array
    } kData;
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pHeap;   // guessed name
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// A list of fixed-size pages of N objects each; new objects go to the current page.
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];   // a page holds N objects before its next-page link
        Page* pNext;
    };

    struct const_iterator
    {
        const_iterator(const T* apPos, const Page* apPage) : pPos(apPos), pPage(apPage) {}

        bool operator!=(const const_iterator& arOther) const { return pPos != arOther.pPos; }
        const T& operator*() const { return *pPos; }
        void operator++()
        {
            if (++pPos >= pPage->aItems + N)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pPos = pPage->aItems;
            }
        }

        const T* pPos;
        const Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
    ~BSTObjectArena();

    const_iterator end() const
    {
        const T* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->aItems + N && pCurr->pNext)
            pPos = pCurr->pNext->aItems;
        return const_iterator(pPos, 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    unsigned int Size;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->uiCapacity & 0x7fffffffu, sizeof(T));
        if (uiIndex != uint32_t(-1))
            new (static_cast<T*>(this->GetData()) + uiIndex) T(arItem);
        return uiIndex;
    }

    template <class U, class Alloc, unsigned int N>
    bool CopyTo(BSTObjectArena<U, Alloc, N>& arArena) const;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class BGSKeyword;

namespace BGSAnimationSubGraphDataSingleton
{
    enum Role
    {
    };
}

// src: PC_PDB_2019 (struct SubGraphData, 112 bytes)
struct SubGraphData
{
    SubgraphIdentifier Identifier;
    BSTSmallArray<const BGSKeyword*, 1> ActorKeywordA;
    BSTSmallArray<const BGSKeyword*, 1> TargetKeywordA;
    BSTSmallArray<BSFixedString, 1> AnimationPathA;
    BGSAnimationSubGraphDataSingleton::Role eRole;
    BSFixedString GraphName;
    unsigned int uiRank;
    unsigned int uiOrder;
    unsigned short OwnedRaceIndex;
    bool bFirst;
};

class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbBehaviorGraph;
class hkbProjectData;
class hkbAnimationBindingSet;
class hkbSpatialQueryInterface;
class hkbWorld;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;

// src: PC_PDB_2019 (class hkbCharacter, 216 bytes)
class hkbCharacter : public hkReferencedObject
{
public:
    virtual ~hkbCharacter();

    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;
    unsigned __int64 m_userData;
    short m_currentLod;
    short m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

struct BSIntrusiveRefCounted
{
    volatile uint32_t uiRefCount;
};

class BSIRagdollDriver
{
public:
    virtual ~BSIRagdollDriver();
};

// BSTEventSource layout: lock, sinks, pending registers, pending unregisters, notifying flag.
template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<void*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<void*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<void*, BSTArrayHeapAllocator> pPendingUnregistersA;
    int8_t cNotifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
struct BSFlattenedBoneRef;
class BShkNonTransformController;
struct BSBoneLODSetting;
class hkbEventPayload;
class NiAVObject;
class BShkbAnimationGraphSwapData;
class bhkWorld;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BShkbHkxDB { struct ProjectDBData; }

// src: PC_PDB_2019 (class BShkbAnimationGraph, 976 bytes); the field types are reduced to their sizes.
class BShkbAnimationGraph : public BSIRagdollDriver,
                            public BSIntrusiveRefCounted,
                            public BSTEventSource<BSActiveGraphIfInactiveEvent>,
                            public BSTEventSource<BSAnimationGraphEvent>,
                            public BSTEventSource<BSMovementDataChangedEvent>,
                            public BSTEventSource<BSSubGraphActivationUpdate>,
                            public BSTEventSource<BSTransformDeltaEvent>
{
public:
    struct PushediStateInfo
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
    };

    struct PushedSpeedContourInfo
    {
        uint64_t uiUnknown00;   // meaning unknown
        uint64_t uiUnknown08;   // meaning unknown
        uint64_t uiUnknown10;   // meaning unknown
    };

    hkbCharacter CharacterInstance;
    BSTArray<BSFlattenedBoneRef*, BSTArrayHeapAllocator> BoneMappingA;   // element type reduced to a pointer
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting*, BSTArrayHeapAllocator> BoneLODA;   // element type reduced to a pointer
    BSTSmallArray<hkRefPtr<hkbEventPayload>, 1> LoadedEventPayloadA;
    BSTSmallArray<BSTTuple<int, PushediStateInfo>, 1> iStateQueueA;
    BSTSmallArray<PushedSpeedContourInfo, 1> SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];   // the real two-entry array
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void* ProjectHandle;   // a resource handle (one pointer); its type is not modelled
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
    unsigned __int64 uiHolderID;
    NiPointer<NiAVObject> spSkeletonRoot;
    hkbGeneratorOutput* pOutput;
    hkbGeneratorOutput* pLastOutput;
    BShkbAnimationGraphSwapData* pSwapData;
};

class BSBehaviorGraphSwapSingleton
{
public:
    bool InitializeSubGraph(BShkbAnimationGraph& arAnimGraph, const BSFixedString& arGraphName,
                            const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arAnimationPathA,
                            const BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arDynamicAnimationsA,
                            const IO_TASK_PRIORITY& areTaskPriority, SubgraphHandle& arHandle);
};

// The swap singleton's instance pointer (not named in the symbols).
extern BSBehaviorGraphSwapSingleton* DAT_145a58600;

namespace BSBehaviorGraphSwapUtils
{
    bool ConvertFromSubGraphHandleToID(const SubgraphHandle& arHandle, SubgraphIdentifier& arIdentifier);
}

class AIProcess
{
public:
    bool AddSubGraphIdleManagerRoot(const BSFixedString& arGraphName, bool abFirst, const SubgraphIdentifier& arIdentifier);
};

namespace
{
    // Starts loading each sub-graph whose first-person flag matches, and collects the handles.  Field names guessed.
    template <class HandleArray>
    class SubgraphDataLoadingFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BShkbAnimationGraph& arAnimGraph);

        const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc, 32>& rSubGraphDataA;
        AIProcess* pProcess;
        HandleArray& rSubgraphHandleA;
        IO_TASK_PRIORITY eTaskPriority;
        bool bFirst;
        bool bAnyInitialized;
    };

    // src: PC_PDB_2019 0x140f97700
    template <class HandleArray>
    BSContainer::ForEachResult SubgraphDataLoadingFunctor<HandleArray>::operator()(BShkbAnimationGraph& arAnimGraph)
    {
        if (arAnimGraph.pSwapData)
        {
            for (const SubGraphData& rData : rSubGraphDataA)
            {
                SubgraphHandle subgraphHandle;
                FUN_1414a5ba0(&subgraphHandle);
                BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> unusedDynamicAnimationsToLoadA;
                if (rData.bFirst == bFirst)
                {
                    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> animationPathA;
                    rData.AnimationPathA.CopyTo(animationPathA);
                    if (DAT_145a58600->InitializeSubGraph(arAnimGraph, rData.GraphName, animationPathA,
                                                          unusedDynamicAnimationsToLoadA, eTaskPriority, subgraphHandle))
                    {
                        bAnyInitialized = true;
                        rSubgraphHandleA.Add(subgraphHandle);
                        if (pProcess)
                        {
                            SubgraphIdentifier identifierForProcess;
                            FUN_1414a5bd0(&identifierForProcess);
                            BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(subgraphHandle, identifierForProcess);
                            pProcess->AddSubGraphIdleManagerRoot(rData.GraphName, bFirst, identifierForProcess);
                        }
                    }
                }
            }
        }
        bFirst = true;
        return BSContainer::kContinue;
    }

    template BSContainer::ForEachResult SubgraphDataLoadingFunctor<BSTSmallArray<SubgraphHandle, 2> >::operator()(BShkbAnimationGraph& arAnimGraph);
}
