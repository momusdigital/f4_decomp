#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include "BSScrapArray.h"

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
class BSSafeSleep {
  unsigned uiCounter;

public:
  BSSafeSleep() : uiCounter(0) {}
  void Sleep() {
    if (uiCounter < 10000) {
      ++uiCounter;
      ::Sleep(0);
    } else {
      ::Sleep(1);
    }
  }
};

inline void BSSpinLock::Lock(const char *) {
  unsigned thread = GetCurrentThreadId();
  long *count = (long *)&lockCount;
  if (owningThread == thread) {
    _InterlockedIncrement(count);
  } else {
    BSSafeSleep waiter;
    while (_InterlockedCompareExchange(count, 1, 0))
      waiter.Sleep();
    owningThread = thread;
    _mm_mfence();
  }
}

template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<BSFixedString, BSFixedString> StringPair;

__forceinline void DestructItems(StringPair* first, unsigned aiCount) {
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~StringPair();
}

template<class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(unsigned count) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        this->InitialReserve(functor, count, sizeof(T));
    }
    void Clear() {
        T* item = static_cast<T*>(this->QBuffer());
        if (item) {
            DestructItems(item, this->size);
            this->size = 0;
        }
    }
    ~BSScrapArray() {
        T* item = static_cast<T*>(this->QBuffer());
        if (item) {
            DestructItems(item, this->size);
            this->Deallocate();
            this->size = 0;
        }
    }
};
typedef BSScrapArray<StringPair> ScrapQueue;

struct EventQueue : BSTArray<StringPair, BSTArrayHeapAllocator> {
    bool QEmpty() const { return size == 0; }
    void ReserveAdditional(unsigned extra) {
        unsigned uiCapacity = QAllocSize();
        unsigned auiNewAllocSize = size + extra;
        if (auiNewAllocSize > uiCapacity) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
            SetAllocSize(functor, uiCapacity, auiNewAllocSize, sizeof(StringPair));
        }
    }
    void Clear() {
        StringPair* item = static_cast<StringPair*>(data);
        if (item) {
            DestructItems(item, size);
            size = 0;
        }
    }
};

// The local MoveTo specialization transfers string pairs from the heap to scrap storage.
extern void MoveTo_BSAnimationGraphManager_2(BSTArray<StringPair, BSTArrayHeapAllocator>& arSource, ScrapQueue& arDest);

class BSAnimationGraphManager;
class BShkbAnimationGraph : public BSIntrusiveRefCounted {
public:
    virtual ~BShkbAnimationGraph();
private:
    friend class BSAnimationGraphManager;
    void GenerateImpl(ScrapQueue* apEventQueue);
    void BroadcastQueuedEventsImpl(const ScrapQueue& arEvents);
};

template<class T> struct BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> class BSTSmartPointer;
template<> class BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> {
public:
    BShkbAnimationGraph* p;
    BSTSmartPointer() : p(0) {}
    BSTSmartPointer& operator=(BShkbAnimationGraph* graph) {
        if (graph != p) {
            if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0)
                delete p;
            p = graph;
            if (p)
                _InterlockedIncrement((long*)&p->uiRefCount);
        }
        return *this;
    }
    ~BSTSmartPointer() {
        if (p && _InterlockedDecrement((long*)&p->uiRefCount) == 0)
            delete p;
    }
};

extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned id) : previous(etMemContextS) {
        etMemContextS = id;
    }
    ~MemoryContext() { etMemContextS = previous; }
};

struct GraphArray {
    uint32_t capacity;
    union {
        BShkbAnimationGraph* local;
        BShkbAnimationGraph** heap;
    } data;
    uint32_t size;
    BShkbAnimationGraph* operator[](unsigned i) {
        unsigned isLocal = capacity >> 31;
        BShkbAnimationGraph** items = isLocal ? &data.local : data.heap;
        return items[i];
    }
};

struct BSAnimationGraphEvent;
class BSAnimationGraphChannel;
typedef BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> ChannelPtr;

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    class DependentManagerSmartPtr;
    BSTArray<ChannelPtr, BSTArrayHeapAllocator> spBoundChannelA;
    BSTArray<ChannelPtr, BSTArrayHeapAllocator> spBumpedChannelA;
    GraphArray spGraphA;
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> spSubManagersA;
    EventQueue EventQueueA;
    char VariableCache[0x40];
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    unsigned uiActiveGraph;
    unsigned uiGenerateDepth;

    void Generate();
};

// src: PC_PDB_2019 0x1416081f0
void BSAnimationGraphManager::Generate() {
    MemoryContext context(0x73);
    ScrapQueue eventQueueA(32);
    BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount> spGraph;
    {
        BSAutoLock<BSSpinLock> lock(slUpdateLock);
        if (!EventQueueA.QEmpty())
            MoveTo_BSAnimationGraphManager_2(EventQueueA, eventQueueA);
        EventQueueA.ReserveAdditional(32);
        if (uiActiveGraph < spGraphA.size && spGraphA[uiActiveGraph]) {
            spGraph = spGraphA[uiActiveGraph];
            spGraph.p->GenerateImpl(&eventQueueA);
        }
    }
    if (uiGenerateDepth == 0) {
        uiGenerateDepth = 1;
        if (spGraph.p) {
            bool bHasEvents = true;
            for (unsigned i = 0; i < 5 && bHasEvents; ++i) {
                spGraph.p->BroadcastQueuedEventsImpl(eventQueueA);
                eventQueueA.Clear();
                BSAutoLock<BSSpinLock> lock(slUpdateLock);
                bHasEvents = !EventQueueA.QEmpty();
                if (bHasEvents)
                    MoveTo_BSAnimationGraphManager_2(EventQueueA, eventQueueA);
            }
        }
        {
            BSAutoLock<BSSpinLock> lock(slUpdateLock);
            EventQueueA.Clear();
        }
        --uiGenerateDepth;
    }
}
