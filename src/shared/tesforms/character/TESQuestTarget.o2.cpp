// Functions of shared/tesforms/character/TESQuestTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1405fcb90  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}

// @f4 0x1405fcbf0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_AddUninitialized {
struct TESQuestTarget_REF_DATA;  // TESQuestTarget::REF_DATA

// BSTArray<TESQuestTarget::REF_DATA*, BSTArrayHeapAllocator>
struct TESQuestTarget_REF_DATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESQuestTarget_REF_DATAPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESQuestTarget_REF_DATA*));
}
}   // namespace ns_BSTArray_TESQuestTarget_REF_DATA_BSTArrayHeapAllocator_AddUninitialized
