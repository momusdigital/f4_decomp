// Functions of bspathfinding/MovementControllerAI in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "shared/MovementArbiter.h"

// @f4 0x1424ef550  bscore/BSTArray.inl:641
// src: PC_PDB_2019 0x1424ef550

struct BSTSmartPointerIntrusiveRefCount {};

class MovementControllerAI {
public:
    class ActiveArbiterSmartPtr {
    public:
        unsigned __int64 m_value;
    };
};

struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : pPtr(o.pPtr) {
        if (pPtr) _InterlockedIncrement(&((RefCountedBase*)pPtr)->refCount);
    }
    ~BSTSmartPointer() throw() {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

template <unsigned int NBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[NBytes];
    };
    __forceinline void* Data() const {
        return (capacity & 0x80000000u) ? (void*)inlineBuffer : heapBuffer;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class T1, class T2>
    uint32_t Add(T1 aP0, T2 aP1);
};

extern "C" { extern char BSTArrayBase_IAllocatorFunctor_vftable[]; }

// src: PC_PDB_2019 0x1424ef550
template <class T, class Allocator>
template <class T1, class T2>
uint32_t BSTArray<T, Allocator>::Add(T1 aP0, T2 aP1)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(
        (BSTSmallArrayHeapAllocator<16>*)this);
    uint32_t index = ((BSTArrayBase*)((char*)this + 24))->AddUninitialized(
        functor, ((BSTSmallArrayHeapAllocator<16>*)this)->capacity & 0x7fffffffu, 8);
    *(void**)&functor = (void*)BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != (uint32_t)-1) {
        BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> value(aP0);
        BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>* pv = &value;
        MovementControllerAI::ActiveArbiterSmartPtr* item =
            (MovementControllerAI::ActiveArbiterSmartPtr*)((BSTSmallArrayHeapAllocator<16>*)this)->Data() + index;
        if (item) {
            item->m_value = (unsigned __int64)pv->pPtr;
            if (pv->pPtr) _InterlockedIncrement(&((RefCountedBase*)pv->pPtr)->refCount);
            item->m_value &= ~1ull;
            item->m_value |= (unsigned char)aP1;
        }
    }
    return index;
}

template uint32_t BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16> >::Add<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, bool>(BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, bool);
