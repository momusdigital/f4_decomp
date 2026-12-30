// Functions of shared/animation/AnimationSystemUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "shared/SubgraphHandle.h"

// @f4 0x140803b40  shared/animation/AnimationSystemUtils.cpp:1791
// src: PC_PDB_2019 0x140803b40
// bool AnimationSystemUtils::IsAnimationSubGraphLoaded(const BSTSmartPointer<BSAnimationGraphManager>&,
// const BSTSmallArray<SubgraphHandle,2>&, const IO_TASK_PRIORITY&) (Shared/Animation/AnimationSystemUtils.cpp):
// true when there is nothing to check; otherwise asks every behaviour graph of the manager whether the sub-graphs
// are loaded (the query starts out true).

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(const BSTArray& arOther);
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    bool empty() const { return this->size == 0; }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};


// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
};

// The sub-behaviour "loaded" query (anonymous namespace in the original).
struct LocalSubBehaviorLoadedQueryFunctor
{
    LocalSubBehaviorLoadedQueryFunctor(const BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> >& arHandles,
                                           const IO_TASK_PRIORITY& arePriority)
        : HandlesA(arHandles), ePriority(arePriority), bResult(true)
    {
    }

    BSTArray<SubgraphHandle, BSTSmallArrayHeapAllocator<16> > HandlesA;   // 00
    IO_TASK_PRIORITY ePriority;                                            // 20
    bool bResult;                                                          // 24
};

// src: PC_PDB_2019 (AnimationSystemUtils::VisithkbGraphFunctor<F>)
template <class F>
struct VisithkbGraphFunctor
{
    F* pFunctor;
};

// src: PC_PDB_2019 (BSAnimationGraphManager)
class BSAnimationGraphManager
{
public:
    // ForEachAnimationGraph<VisithkbGraphFunctor<SubBehaviorLoadedQueryFunctor> >
    void ForEachAnimationGraph(VisithkbGraphFunctor<LocalSubBehaviorLoadedQueryFunctor>& arFunctor);
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>, reduced)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (AnimationSystemUtils)
namespace AnimationSystemUtils {

bool IsAnimationSubGraphLoaded(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspGraphManager,
                               const BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandleA,
                               const IO_TASK_PRIORITY& arePriorityC)
{
    bool bLoaded = arSubGraphHandleA.empty();
    if (!bLoaded && arspGraphManager) {
        LocalSubBehaviorLoadedQueryFunctor myloadedQuery(arSubGraphHandleA, arePriorityC);
        VisithkbGraphFunctor<LocalSubBehaviorLoadedQueryFunctor> myhkbVisitor = { &myloadedQuery };
        arspGraphManager->ForEachAnimationGraph(myhkbVisitor);
        bLoaded = myloadedQuery.bResult;
    }
    return bLoaded;
}

}   // namespace AnimationSystemUtils
