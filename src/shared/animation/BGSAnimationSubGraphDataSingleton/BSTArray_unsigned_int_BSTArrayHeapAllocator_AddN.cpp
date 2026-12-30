#include "f4_common.h"
#include "BSTArray.h"

// Grows the allocated block so the array can hold auiNewAllocSize elements.
// src: PC_PDB_2019 0x141b10f40
bool BSTArrayBase_SetAllocSize(BSTArrayBase* apSelf, const BSTArrayBase::IAllocatorFunctor& arFunctor,
	uint32_t auiAllocSize, uint32_t auiNewAllocSize, uint32_t auiElemSize);

// A growable array: heap allocator at 0, element count at 16.
// src: PC_PDB_2019 0x1400357e0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	uint32_t AddN(const T& aValue, uint32_t aiHowMany);
};

typedef BSTArray<unsigned int, BSTArrayHeapAllocator> UIntArray;

// Appends aiHowMany copies of aValue and returns the first new index, or -1 on failure.
// src: PC_PDB_2019 0x1400357e0
template <>
uint32_t UIntArray::AddN(const unsigned int& aValue, uint32_t aiHowMany)
{
	uint32_t uiOldSize = size;
	uint32_t uiHowMany = aiHowMany;
	const unsigned int* pValue = &aValue;
	uint32_t uiCapacity = capacity;

	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
	if (!BSTArrayBase_SetAllocSize(this, functor, uiCapacity, uiOldSize + uiHowMany, sizeof(unsigned int))) {
		return static_cast<uint32_t>(-1);
	}

	unsigned int* pItem = static_cast<unsigned int*>(data) + size;
	if (uiHowMany) {
		size_t n = uiHowMany;
		do {
			if (pItem) {
				*pItem = *pValue;
			}
			++pItem;
			--n;
		} while (n);
	}
	size += aiHowMany;
	return uiOldSize;
}
