#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "types/BSActorPathingMessage.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

extern __declspec(thread) int32_t etMemContextS;

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// Waits between turns of a spin loop: yields the time slice for the first 10000 turns, then sleeps 1 ms per turn.
// src: symbol map (class name, from the BSSafeSleep& parameter of REntryCache::AcquireReadCtrl); members reasoned
class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}
    void Sleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            ::Sleep(0);
        } else {
            ::Sleep(1);
        }
    }

    uint32_t uiCounter;
};

struct BSIntrusiveRefCounted {
    uint32_t DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* pTemp = pObject;
        if (pTemp && pTemp->DecRef() == 0)
            delete pTemp;
    }

    T* pObject;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t uiCapacity;
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? &pHeap : pHeap; }

    void* pHeap;
    void* unk10;
    void* unk18;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }

    uint32_t QSize() const { return size; }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::QBuffer())[auiIndex]; }

private:
    void DestructItems(uint32_t auiFirst, uint32_t auiCount);
};

template <class T, class Allocator>
inline void BSTArray<T, Allocator>::DestructItems(uint32_t auiFirst, uint32_t auiCount)
{
    T* pItem = static_cast<T*>(Allocator::QBuffer()) + auiFirst;
    for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
        pItem->~T();
}


template <>
void BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> >::DestructItems(uint32_t auiFirst, uint32_t auiCount);

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    BSTArray<BSActorPathingMessage, BSTSmallArrayHeapAllocator<24> > Messages;
};

class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
};

class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
    ~BSPathingLocation();

    void* unk00;
    void* unk08;
    BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    BSPathingCell* spCell_pPtr;
    void* unk28;
};

class MovementMessage;
class BSPathingNode {
public:
    ~BSPathingNode();

    void* unk00;
    void* unk08;
    BSNavmeshInfo* Location_pNavMesh;
    void* Location_pNavMeshes;
    BSPathingCell* Location_spCell_pPtr;
    void* unk28;
    MovementMessage* spActionAtNode_pPtr;
    void* unk38;
    void* unk40;
};

struct BSRayCastPathRequest {
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    void* unk00;
    BSTSmartPointer<BSPathingRequest> spRequest;
    BSPathingLocation Start;
    BSPathingLocation Goal;
    BSTArray<void*> unk70;
};

struct BSRayCastPath {
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    int32_t eType;
    int32_t eResult;
    BSTArray<BSPathingNode> Nodes;
};

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};

namespace {
class PathManagerServer {
public:
    uint64_t uiUnknown00;
    uint64_t uiUnknown08;
    uint64_t uiUnknown10;
    uint64_t uiUnknown18;
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint64_t uiUnknown40;
    uint64_t uiUnknown48;
    uint64_t uiUnknown50;
    uint64_t uiUnknown58;
    uint64_t uiUnknown60;
    uint64_t uiUnknown68;
    uint64_t uiUnknown70;
};
}

class PathManagerMessage;

class PathManagerImpl {
public:
    enum PATH_MANAGER_STATE
    {
    };

    PathManagerServer Server;
    BSSpinLock TaskletsCompleteQueueLock;
    BSTArray<PathManagerMessage> TaskletsCompleteQueue;
    PATH_MANAGER_STATE eState;
    uint32_t iPauseRetryCount;
    BSSpinLock TaskCountLock;
    uint32_t iCurrentTaskCount;
};

class BSPathManager;

extern uint32_t BSPathManager_QInstance_local_static_guard;
extern BSPathManager BSPathManager_QInstance_instance;
void atexit_BSPathManager_QInstance_instance();

class BSPathManager {
public:
    BSPathManager() : uiUnknown08(0), uiUnknown10(0), bForceImmediate(false) { pImpl = 0; }

    // The function-local static instance and its guard written out by hand: their data has no names yet
    static BSPathManager* QInstance()
    {
        if (!(BSPathManager_QInstance_local_static_guard & 1)) {
            BSPathManager_QInstance_local_static_guard |= 1;
            new (&BSPathManager_QInstance_instance) BSPathManager;
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        return &BSPathManager_QInstance_instance;
    }

    PathManagerImpl* pImpl;
    uint64_t uiUnknown08;  // UpdateTimer, a BSPrecisionTimer (layout unknown here)
    uint64_t uiUnknown10;
    bool bUnknown18;       // PerformanceTimer, a BSPerformanceTimer
    bool bForceImmediate;
};

extern int32_t ActivePathingTaskDatas;

class PathingTaskData : public BSIntrusiveRefCounted {
public:
    ~PathingTaskData();

    BSTSmartPointer<BSPathingRequest> spRequest;
    BSTSmartPointer<BSPathingSolution> spSolution;
    IPathBuilder* pPathBuilder;
    PathingTaskData* pNext;
    BSSpinLock RayCastLock;
    BSTArray<BSRayCastPathRequest*> RayCastRequests;
    BSTArray<BSRayCastPath*> RayCastPaths;
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
    bool bWaitingForRayCasts;
    bool bWaitingForHavokPath;
    bool bRunning;
    bool bYielding;
    bool bAttachFailed;
    bool bFirstOfJobBatch;
};

// src: PC_PDB_2019 0x1424a53b0
PathingTaskData::~PathingTaskData()
{
    --ActivePathingTaskDatas;
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x4a), false, 0, 0);
    for (uint32_t i = 0; i < RayCastRequests.QSize(); ++i) {
        delete RayCastRequests[i];
        delete RayCastPaths[i];
    }
    delete pPathBuilder;
    if (bRunning) {
        PathManagerImpl* pImpl = BSPathManager::QInstance()->pImpl;
        uint32_t uiThread = GetCurrentThreadId();
        if (pImpl->TaskCountLock.owningThread == uiThread) {
            _InterlockedIncrement((long*)&pImpl->TaskCountLock.lockCount);
        } else {
            BSSafeSleep kSleep;
            while (_InterlockedCompareExchange((long*)&pImpl->TaskCountLock.lockCount, 1, 0) != 0)
                kSleep.Sleep();
            pImpl->TaskCountLock.owningThread = uiThread;
            _mm_mfence();
        }
        --pImpl->iCurrentTaskCount;
        pImpl->TaskCountLock.Unlock();
    }
}
