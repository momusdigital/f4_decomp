#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "NiAVObject.h"
#include "NiPointer.h"
#include "shared/BSPathingRequest.h"
#include "types/PathingTaskData.h"

class PathManagerServer;
extern "C" PathManagerServer* PathManagerServer_ctor(PathManagerServer* server);
extern "C" BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* array);

class PathManagerServer {
public:
    PathManagerServer() { PathManagerServer_ctor(this); }

private:
    uint64_t serverState[0x78 / sizeof(uint64_t)];
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T, unsigned int Capacity> class BSTCommonStaticMessageQueue;

namespace BSTLocklessQueue {

template <class T, unsigned int Capacity, unsigned int Policy>
class PtrMultiProdCons;

template <class Queue, class T, unsigned int Capacity, unsigned int Policy>
class __declspec(align(128)) ObjQueueBase {
    template <class Item, unsigned int Count> friend class ::BSTCommonStaticMessageQueue;

    ObjQueueBase();

    unsigned char queueState[0x2c00];
};

}

template <class T, unsigned int Capacity>
class BSTCommonStaticMessageQueue {
    typedef BSTLocklessQueue::PtrMultiProdCons<T, 2 * Capacity, 0> Ring;
    typedef BSTLocklessQueue::ObjQueueBase<Ring, T, Capacity, 0> Pool;

public:
    BSTCommonStaticMessageQueue() : pool(ConstructPool(storage)) {}
    virtual ~BSTCommonStaticMessageQueue();
    virtual bool Push(const T& message);
    virtual bool TryPush(const T& message);
    virtual bool Pop(T& message);
    virtual bool TryPop(T& message);

private:
    static Pool* ConstructPool(void* buffer)
    {
        if (Pool* pool = static_cast<Pool*>(buffer)) {
            ::new (pool) Pool;
            return pool;
        }
        return 0;
    }

    __declspec(align(128)) unsigned char storage[sizeof(Pool)];
    Pool* pool;
};

class PendingResourceList {
public:
    PendingResourceList()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }

private:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
    uint32_t padding;
};


struct PathTaskEntry {
    BSPathingRequest* request;
    PathingTaskData* task;
    PathTaskEntry* next;
};

extern "C" const PathTaskEntry BSTScatterTableKernel_deadbeef_PathingTaskData; // Scatter table chain terminator.

class ActivePathTasks {
public:
    ActivePathTasks() : capacity(0), freeCount(0), lastFree(0), terminator(&BSTScatterTableKernel_deadbeef_PathingTaskData), entries(0) {}

private:
    uint32_t padding;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const PathTaskEntry* terminator;
    uint64_t allocator;
    PathTaskEntry* entries;
};

class InitializingSpinLock : public BSSpinLock {
public:
    InitializingSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

class PathManagerImpl {
public:
    PathManagerImpl();

private:
    PathManagerServer server;
    InitializingSpinLock pendingResourcesLock;
    PendingResourceList pendingResources;
    uint64_t pauseRequests;
    InitializingSpinLock taskletLock;
    uint32_t activeTasklets;
    bool taskletsPaused;
    InitializingSpinLock queueLock;
    uint32_t pendingPathRequests;
    BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 256> pendingSceneObjects;
    BSTCommonStaticMessageQueue<NiPointer<NiAVObject>, 256> finishedSceneObjects;
    BSReadWriteLock taskLock;
    uint64_t taskTableAlignment;
    ActivePathTasks activeTasks;
};

// src: PC_PDB_2019 0x1424a6ba0
PathManagerImpl::PathManagerImpl()
    : pendingResourcesLock(InitializingSpinLock()), pauseRequests(0), taskletLock(InitializingSpinLock()),
      activeTasklets(0), taskletsPaused(false), queueLock(InitializingSpinLock()), pendingPathRequests(0)
{
}
