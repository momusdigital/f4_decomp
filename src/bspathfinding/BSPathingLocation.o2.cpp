// Functions of bspathfinding/BSPathingLocation in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x142489790  bspathfinding/BSPathingLocation.cpp:469
namespace ns_BSPathingLocation_GetNavMeshInfos {
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArray_CopyTo_BSNavmeshInfo_BSPathingLocation(void* p);

class Source {
public:
    bool Fill(ScrapArray* out);

    void* pad0;
    void* pad1;
    void* item;
    void* other;
};

bool Source::Fill(ScrapArray* arRetInfos)
{
    if (arRetInfos->data) {
        arRetInfos->size = 0;
    }
    if (item) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(arRetInfos);
        uint32_t index = arRetInfos->AddUninitialized(functor, arRetInfos->capacity, 8);
        if (index != 0xffffffff) {
            void** slot = (void**)((uint8_t*)arRetInfos->data + (uint64_t)index * 8);
            if (slot) {
                *slot = item;
            }
        }
    } else {
        if (other) {
            BSTArray_CopyTo_BSNavmeshInfo_BSPathingLocation(other);
        }
    }
    return arRetInfos->size != 0;
}
}   // namespace ns_BSPathingLocation_GetNavMeshInfos

// @f4 0x14248c1b0  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_BSNavmeshInfo_BSScrapArrayAllocator_SetAllocSize
