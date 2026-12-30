// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "hkPlanarPrelude.h"
#include <string.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x141db0640  bscore/BSTArray.inl:629
namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_Add_NiPoint3 {
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
};
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(NiPoint3 p) : NiPoint3(p.x, p.y, p.z) {}
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template<class A> unsigned int Add(A aP0);
};
// src: PC_PDB_2019 0x141db0640
template<> template<>
unsigned int BSTArray<NiPoint3A, BSTArrayHeapAllocator>::Add<NiPoint3>(NiPoint3 aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    const unsigned int index = AddUninitialized(allocator, capacity, sizeof(NiPoint3A));
    if (index != ~0u)
    {
        NiPoint3 point(aP0);
        new (static_cast<NiPoint3A*>(data) + index) NiPoint3A(point);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPoint3A_BSTArrayHeapAllocator_Add_NiPoint3

// @f4 0x141db13e0  bscore/BSTArray.inl:56
namespace ns_BSTArray_ctor_BSClothUtils {
// Constructs a BSTArray of 64-byte elements with room reserved for a_capacity of them.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);
void BSTArrayBase_ctor(BSTArrayBase* a_base);
void BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_capacity, uint32_t a_itemSize);

struct Array64
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	Array64* BSTArray_ctor_BSClothUtils(uint32_t a_capacity);
};

Array64* Array64::BSTArray_ctor_BSClothUtils(uint32_t aiReserveSize)
{
	BSTArrayHeapAllocator_ctor(&allocator);
	BSTArrayBase_ctor(&base);
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
	BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 0x40);
	return this;
}
}   // namespace ns_BSTArray_ctor_BSClothUtils
