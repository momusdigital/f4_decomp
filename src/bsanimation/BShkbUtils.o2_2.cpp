// Functions of bsanimation/BShkbUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include "havok_base.h"

// @f4 0x14170aeb0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_hkRefPtr_hkbBehaviorGraph_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<hkRefPtr<hkbBehaviorGraph>>: a BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>.
class HkRefPtrHkbBehaviorGraphScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    HkRefPtrHkbBehaviorGraphScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HkRefPtrHkbBehaviorGraphScrapArray* HkRefPtrHkbBehaviorGraphScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 8  /* sizeof(hkRefPtr<hkbBehaviorGraph>) */);
    return this;
}
}   // namespace ns_BSScrapArray_hkRefPtr_hkbBehaviorGraph_ctor

// @f4 0x14170af20  bscore/BSTArray.inl:56
namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hkRefPtr<hkbBehaviorGraph>, BSScrapArrayAllocator>
class HkRefPtrHkbBehaviorGraphScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HkRefPtrHkbBehaviorGraphScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HkRefPtrHkbBehaviorGraphScrapBSTArray* HkRefPtrHkbBehaviorGraphScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 8  /* sizeof(hkRefPtr<hkbBehaviorGraph>) */);
    return this;
}
}   // namespace ns_BSTArray_hkRefPtr_hkbBehaviorGraph_BSScrapArrayAllocator_ctor
