// Functions of bsgraphics/BSGraphicsUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <string.h>
#include <wchar.h>
#include "BSScrapArray.h"
#include <new>
#include <emmintrin.h>
#include "NiAVObject.h"

// @f4 0x141d2f3e0
namespace ns_NiParticlesData_SortData_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);

class ScrapHeap;


// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class NiParticlesData
{
public:
    struct SortData
    {
        ~SortData();

        float SortDir[4];
        BSScrapArray<unsigned short> usRenderOrderA;
        BSScrapArray<float> fDepthA;
    };
};

// src: PC_PDB_2019 0x141d2f3e0
NiParticlesData::SortData::~SortData()
{
}
}   // namespace ns_NiParticlesData_SortData_dtor

// @f4 0x141d2f7c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_AddUninitialized_BSGraphicsUtility {
// src: PC_PDB_2019 0x141d2f7c0 (BSGraphics/BSGraphicsUtility.cpp)
// BSTArray<NiAVObject const*, BSTArrayHeapAllocator>::AddUninitialized()



template <class T, class A = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
	unsigned int AddUninitialized()
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template unsigned int BSTArray<const NiAVObject*, BSTArrayHeapAllocator>::AddUninitialized();
}   // namespace ns_BSTArray_NiAVObject_BSTArrayHeapAllocator_AddUninitialized_BSGraphicsUtility
