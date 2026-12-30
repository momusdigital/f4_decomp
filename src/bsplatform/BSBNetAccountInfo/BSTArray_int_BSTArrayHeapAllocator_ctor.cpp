#include "f4_common.h"
#include "BSTArray.h"

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_ctor(BSTArrayBase& base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_dtor(BSTArrayBase& base);
bool BSTArrayBase_InitialReserve(BSTArrayBase& base,
    const BSTArrayBase::IAllocatorFunctor& functor, unsigned int reserveSize,
    unsigned int itemSize);

// Delegate base construction and cleanup to the engine using the shared layouts.
class BSTArrayHeapStorage : public BSTArrayHeapAllocator
{
protected:
    BSTArrayHeapStorage() { BSTArrayHeapAllocator_ctor(*this); }
    ~BSTArrayHeapStorage() { BSTArrayHeapAllocator_dtor(*this); }
};

class BSTArrayStorageBase : public BSTArrayBase
{
protected:
    BSTArrayStorageBase() { BSTArrayBase_ctor(*this); }
    ~BSTArrayStorageBase() { BSTArrayBase_dtor(*this); }

    bool InitialReserve(const IAllocatorFunctor& functor, unsigned int reserveSize, unsigned int itemSize)
    {
        return BSTArrayBase_InitialReserve(*this, functor, reserveSize, itemSize);
    }
};

// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
    FunctorScope(A* apAllocator) : functor(apAllocator) {}
    ~FunctorScope() { functor.allocator = 0; }
    BSTArrayAllocatorFunctor<A> functor;
};

template <class T, class Allocator>
class BSTArray;

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapStorage, public BSTArrayStorageBase
{
public:
    explicit BSTArray(unsigned int aiReserveSize);
};

// src: PC_PDB_2019 0x14256c0a0
template <>
BSTArray<int, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize)
{
    FunctorScope<BSTArrayHeapAllocator> scope(this);
    InitialReserve(scope.functor, aiReserveSize, sizeof(int));
}
