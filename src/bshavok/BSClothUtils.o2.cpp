// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "types/ScrapHeap.h"

// @f4 0x141db2c60  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& amValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(amValue));
    new (array->elements + index) void*(amValue);
    return index;
}
}   // namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_Add

// @f4 0x141db2cc0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_BSClothUtils {
namespace BSClothUtils
{
class BSTransformSet
{
public:
    struct DeformationBone
    {
        hkQsTransformf PreviousStepTransform;
        unsigned int uiBoneIndex;
        DeformationBone(DeformationBone&& other) : PreviousStepTransform(other.PreviousStepTransform), uiBoneIndex(other.uiBoneIndex) {}
    };
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(T&& amValue);
};
// src: PC_PDB_2019 0x141db2cc0
template<>
unsigned int BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>::Add(BSClothUtils::BSTransformSet::DeformationBone&& amValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    const unsigned int index = AddUninitialized(allocator, capacity, sizeof(BSClothUtils::BSTransformSet::DeformationBone));
    new (static_cast<BSClothUtils::BSTransformSet::DeformationBone*>(data) + index)
        BSClothUtils::BSTransformSet::DeformationBone(static_cast<BSClothUtils::BSTransformSet::DeformationBone&&>(amValue));
    return index;
}
}   // namespace ns_BSTArray_Add_BSClothUtils

// @f4 0x141db2d30  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_AddUninitialized {
struct Array : public BSScrapArrayAllocator, public BSTArrayBase {
};

// Adds one uninitialised 8-byte item to a scrap-heap array; returns its index.
uint32_t BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_AddUninitialized(Array* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 8);
}
}   // namespace ns_BSTArray_BSDynamicTriShape_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141db2d70  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSClothUtils {
struct BSClothUtils_BSTransformSet_DeformationBone;  // BSClothUtils::BSTransformSet::DeformationBone

// BSTArray<BSClothUtils::BSTransformSet::DeformationBone, BSTArrayHeapAllocator>
struct BSClothUtils_BSTransformSet_DeformationBoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSClothUtils_BSTransformSet_DeformationBoneArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(BSClothUtils::BSTransformSet::DeformationBone) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSClothUtils

// @f4 0x141db2db0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_AddUninitialized {
struct NiPoint3A;  // NiPoint3A

// BSTArray<NiPoint3A, BSTArrayHeapAllocator>
struct NiPoint3AArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPoint3AArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(NiPoint3A) */);
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141db2ee0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BSClothUtils {
// BSTArray_InitialReserve_BSClothUtils: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 64-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BSClothUtils(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_InitialReserve_BSClothUtils(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 64);
}
}   // namespace ns_BSTArray_InitialReserve_BSClothUtils
