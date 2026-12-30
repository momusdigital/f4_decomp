#include "f4_common.h"
#include "BSTArray.h"
#include "shared/PointerEntry.h"
struct IAllocatorFunctor;


// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void* BSTArrayBase_ctor(uint32_t*);
bool BSTArrayBase_InitialReserve(uint32_t*,BSTArrayBase::IAllocatorFunctor*,uint32_t,uint32_t);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_NiPointer_BSInstanceTriShape_BSTArrayHeapAllocator_ctor(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((uint32_t*)&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve((uint32_t*)&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
