#include "f4_common.h"
#include "BSTArray.h"
// src: symbol map
struct BSTArrayBase;

struct ArrayPart
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

struct SyncedSeekInfo
{
    uint32_t uiRefCount;
    ArrayPart WaitingSoundsA;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t elementSize);

SyncedSeekInfo* SyncedSeekInfo_ctor(SyncedSeekInfo* object, uint32_t auiAllocSize)
{
    object->uiRefCount = 0;
    ArrayPart* part = &object->WaitingSoundsA;
    BSTArrayHeapAllocator_ctor(&part->storage);
    BSTArrayBase_ctor(&part->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(&part->storage);
    BSTArrayBase_InitialReserve(&part->base, &reserve, auiAllocSize, sizeof(uint32_t));
    return object;
}
