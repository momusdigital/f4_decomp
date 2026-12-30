#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "types/BSAnimationGraphEvent.h"

class BSIntrusiveRefCounted {
public:
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* pObject;
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate() throw();
    uint32_t uiCapacityAndFlags;
};

template <unsigned int Bytes>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    void* GetBuffer() throw() { return (uiCapacityAndFlags >> 31) ? local : heap; }
    union {
        void* heap;
        char local[Bytes];
    };
};

inline void* GetBuffer(BSTArrayHeapAllocator* a) throw() { return a->data; }
template <unsigned int Bytes>
inline void* GetBuffer(BSTSmallArrayHeapAllocator<Bytes>* a) throw() { return a->GetBuffer(); }

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() throw();
    T* GetData() throw() { return static_cast<T*>(::GetBuffer(static_cast<Allocator*>(this))); }
    __forceinline void DestructItems(uint32_t start, uint32_t count) throw() {
        T* first = GetData() + start;
        for (uint32_t i = 0; i < count; ++i)
            first[i].~T();
    }
    __forceinline void clear() throw() {
        if (GetData()) {
            DestructItems(0, size);
            Allocator::Deallocate();
            size = 0;
        }
    }
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphChannel() throw();
};

class BShkbAnimationGraph {
public:
    virtual ~BShkbAnimationGraph() throw();
    long uiRefCount;
};

class BSAnimationGraphVariableCache {
public:
    ~BSAnimationGraphVariableCache() throw();
    char pad[0x40];
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() throw() {}
    virtual int ProcessEvent(const Event& a_event, void* a_source) = 0;
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {
public:
    class DependentManagerSmartPtr {
    public:
        ~DependentManagerSmartPtr() throw() {
            *reinterpret_cast<uintptr_t*>(&spManager.pObject) &= ~static_cast<uintptr_t>(1);
        }
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spManager;
    };

    virtual ~BSAnimationGraphManager();
    virtual int ProcessEvent(const BSAnimationGraphEvent& a_event, void* a_source);

    BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spBoundChannelA;
    BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> spBumpedChannelA;
    BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>, 1> spGraphA;
    BSTArray<DependentManagerSmartPtr, BSTArrayHeapAllocator> spSubManagersA;
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> EventQueueA;
    BSAnimationGraphVariableCache VariableCache;
    BSSpinLock slUpdateLock;
    BSSpinLock slDependentManagerLock;
    uint32_t uiActiveGraph;
    uint32_t uiGenerateDepth;
};

// src: PC_PDB_2019 0x141607c90
BSAnimationGraphManager::~BSAnimationGraphManager()
{
    spGraphA.clear();
    spBoundChannelA.clear();
    spBumpedChannelA.clear();
    spSubManagersA.clear();
}
