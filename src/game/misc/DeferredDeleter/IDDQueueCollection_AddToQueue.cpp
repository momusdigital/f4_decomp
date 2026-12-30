#include "f4_common.h"
#include <intrin.h>
#include "shared/IGCQueue.h"

// The thread's memory context (see Setting.h).
extern __declspec(thread) uint32_t etMemContextS;

// An object that counts its references and deletes itself on the last release.
class BSIntrusiveRefCounted {
public:
    uint32_t IncRefCount() { return _InterlockedIncrement(&uiRefCount); }
    uint32_t DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphManager();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apPtr) {
        apPtr->IncRefCount();
    }
    template <class T>
    static void Release(T* apPtr) {
        if (apPtr->DecRefCount() == 0) {
            delete apPtr;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) {
        if (pPtr) {
            RefCountPolicy::Acquire(pPtr);
        }
    }
    ~BSTSmartPointer() {
        if (pPtr) {
            RefCountPolicy::Release(pPtr);
        }
    }

    T* pPtr;
};

template <class T, int SIZE>
class QueueWithOverflow {
public:
    void Push(const T& aItem);
};


template <class Policy>
struct DoNothingCleanupPolicy {};
template <class Policy>
struct DoNothingProcessPolicy {};
template <class Policy>
struct DoNothingPostCleanupPolicy {};

namespace {
struct AnimationQueuePolicy {
    typedef BSTSmartPointer<BSAnimationGraphManager> ItemType;
};
}  // namespace

template <class Policy, template <class> class CleanupPolicy, template <class> class ProcessPolicy, template <class> class PostCleanupPolicy>
class CleanupQueue : public IGCQueue {
public:
    uint8_t pad08[0x80 - 0x08];
    QueueWithOverflow<typename Policy::ItemType, 64> ItemQueue;   // +0x80
};

class IDDQueueCollection {
public:
    virtual bool ShouldQueue() = 0;

    template <class T, class Q>
    void AddToQueue(const T& aObject, Q& aQueue);
};

// Files the thread's allocations under one memory context while it lives.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS) { etMemContextS = auiContext; }
    ~ScopedMemoryContext() { etMemContextS = uiPreviousContext; }

    uint32_t uiPreviousContext;
};

// Hands the object to its cleanup queue while queueing is on; otherwise lets it go right away.
// src: PC_PDB_2019 0x140d25480
template <class T, class Q>
void IDDQueueCollection::AddToQueue(const T& aObject, Q& aQueue) {
    if (ShouldQueue()) {
        ScopedMemoryContext context(0x73);
        aQueue.ItemQueue.Push(aObject);
    } else {
        ScopedMemoryContext context(0x73);
        T item(aObject);
    }
}
template void IDDQueueCollection::AddToQueue<BSTSmartPointer<BSAnimationGraphManager>,
                                             CleanupQueue<AnimationQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy> >(
    const BSTSmartPointer<BSAnimationGraphManager>& aObject,
    CleanupQueue<AnimationQueuePolicy, DoNothingCleanupPolicy, DoNothingProcessPolicy, DoNothingPostCleanupPolicy>& aQueue);
