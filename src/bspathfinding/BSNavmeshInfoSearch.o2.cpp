// Functions of bspathfinding/BSNavmeshInfoSearch in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <atomic>

// @f4 0x1424fc720  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSNavmeshInfo_BSScrapArrayAllocator {
struct Array : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Makes room for `extra` more 8-byte items in a scrap-heap array (BSTArrayBase_SetAllocSize) when its capacity is too small.
void AllocateSufficient_BSNavmeshInfo_BSScrapArrayAllocator(Array* arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray->size + auiNumToAdd;
    uint32_t capacity = arArray->capacity;
    if (needed > capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arArray);
        BSTArrayBase_SetAllocSize(arArray, functor, capacity, needed, 8);
    }
}
}   // namespace ns_AllocateSufficient_BSNavmeshInfo_BSScrapArrayAllocator

// @f4 0x1424fdce0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_BSPathingDoor_176 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<176> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 22 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0xb8
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_BSPathingDoor_176(SmallPointerArray* array, void* const& aValue)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSPathingDoor_176

// @f4 0x1424fdf10  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSNavmeshInfo_BSPathingDoor {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0xb0>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSPathingDoor();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSPathingDoor()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0xb0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_BSNavmeshInfo_BSPathingDoor
