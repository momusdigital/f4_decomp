#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <utility>

// BSTArrayBase::InsertUninitialized (not declared in BSTArray.h yet).
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arAllocator, void* apData,
                   uint32_t auiCapacity, uint32_t auiIndex, uint32_t auiItemSize);

// Inline storage of N bytes; the high bit of the capacity word says the elements are in the local buffer.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacityAndFlag & 0x80000000) ? Local : pHeap; }
    uint32_t GetCapacity() const { return uiCapacityAndFlag & 0x7FFFFFFF; }

    uint32_t uiCapacityAndFlag;
    union {
        void* pHeap;
        char Local[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool Insert(unsigned int aiIndex, T&& amValue);

private:
    bool InsertUninitialized(unsigned int aiIndex)
    {
        return BSTArrayBase_InsertUninitialized(reinterpret_cast<BSTArrayBase*>(&this->size), BSTArrayAllocatorFunctor<Allocator>(this),
                             this->GetBuffer(), this->GetCapacity(), aiIndex, sizeof(T));
    }
};

// src: PC_PDB_2019 0x141b127c0
template <>
bool BSTArray<float, BSTSmallArrayHeapAllocator<12> >::Insert(unsigned int aiIndex, float&& amValue)
{
    const bool bInserted = InsertUninitialized(aiIndex);
    if (bInserted)
        new (&static_cast<float*>(GetBuffer())[aiIndex]) float(std::move(amValue));
    return bInserted;
}
