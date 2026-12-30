// Functions of bsplatform/BSBNetAccountManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <memory>
#include <algorithm>
#include <string.h>
#include <cstdint>

// @f4 0x1425bd7d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_dtor {
// src: PC_PDB_2019 0x1425bd7d0
// BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::~BSTArray() (BSPlatform/BSBNetAccountManager.cpp):
// destroys the entitlements, frees the heap block, then the BSTArrayBase and allocator parts.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

namespace BSPlatform
{
    // src: PC_PDB_2019 (BSPlatform::BSEntitlement, 0x30 bytes, out-of-line destructor)
    class BSEntitlement
    {
    public:
        ~BSEntitlement();

        char unk00[0x30];
    };
}

// The allocator and count parts with their (out-of-line) destructors, so the array's destructor unwinds them.
template <class Allocator>
struct BSTArrayAllocatorPart;

template <>
struct BSTArrayAllocatorPart<BSTArrayHeapAllocator> : public BSTArrayHeapAllocator
{
    ~BSTArrayAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : public BSTArrayBase
{
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public BSTArrayAllocatorPart<Allocator>, public BSTArrayBasePart
{
public:
    ~BSTArray()
    {
        if (this->data) {
            unsigned int count = this->size;
            T* items = (T*)this->data;
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

template class BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>;
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_dtor

// @f4 0x1425bf700  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_AddUninitialized {
// src: PC_PDB_2019 0x1425bf700 (BSPlatform/BSBNetAccountManager.cpp)
// BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::AddUninitialized()


namespace BSPlatform
{
	class BSEntitlement
	{
		unsigned char m_storage[48];
	};
}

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

template unsigned int BSTArray<BSPlatform::BSEntitlement, BSTArrayHeapAllocator>::AddUninitialized();
}   // namespace ns_BSTArray_BSPlatform_BSEntitlement_BSTArrayHeapAllocator_AddUninitialized
