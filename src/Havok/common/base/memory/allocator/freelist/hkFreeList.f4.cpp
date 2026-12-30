// Functions of Havok/common/base/memory/allocator/freelist/hkFreeList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419e9aa0  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:299
// Havok 2014.1 hkSort.h
namespace hkAlgorithm
{
	template<typename T, typename L>
	__forceinline void __cdecl quickSort(T *pArr, int iSize, L cmpLess);

	template< typename T, typename L >
	void __cdecl quickSortRecursive(T *pArr, int d, int h, L cmpLess);

	// Havok 2014.1 hkSort.inl
	template<typename T, typename L>
	void __cdecl quickSort(T *pArr, int iSize, L cmpLess)
	{
		if (iSize > 1)
		{
			int	low = 0;
			int high = iSize - 1;
			quickSortRecursive(pArr,low,high, cmpLess);
		}
	}
}

// Havok 2014.1 hkLocalBuffer.h
template <typename T>
class hkFixedArray
{
	public:
		__forceinline T& operator[] (int i) { return m_data[i]; }

	protected:
		__forceinline hkFixedArray() {}

		hkPadSpu<T*> m_data;
		hkPadSpu<int> m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
	public:
		__forceinline hkLocalBuffer(int capacity, const char* what = 0)
		{
			this->m_data = hkAllocateStack<T>(capacity);
			this->m_size = capacity;
		}

		__forceinline ~hkLocalBuffer()
		{
			hkDeallocateStack(this->m_data.val(), this->m_size);
		}
};

// Havok 2014.1 hkFreeList.h
class hkFreeList
{
	public:

		struct Element
		{
			Element* m_next;
		};

		struct Block
		{
			Block* m_next;
			hkUint8* m_elementsAlloc;
			hkUint8* m_elements;
			hk_size_t m_numElements;
		};

	protected:

		static __forceinline hkBool _compareElements( const Element* a, const Element* b ) { return a < b; }

		hkBool32 _calcBlockFree(Block* block);

	protected:

		Element* m_free;
		hk_size_t m_elementSize;
		Block* m_lastIncrementalBlock;
		Block* m_activeBlocks;
		Block* m_freeBlocks;
		hk_size_t m_blockSize;
		hk_size_t m_align;
		hk_size_t m_numBlockElements;
		hkUint8* m_top;
		hkUint8* m_blockEnd;
		hkMemoryAllocator* m_elementAllocator;
		hkMemoryAllocator* m_blockAllocator;
		hk_size_t m_totalNumElements;

	public:

		hk_size_t m_numFreeElements;
};

// hkFreeList::_compareElements (Havok 2014.1 hkFreeList.h), out-of-line copy the map does not name
hkBool hkFreeList_compareElements( const hkFreeList::Element* a, const hkFreeList::Element* b );

// src: PC_PDB_2019 0x1419e9aa0
hkBool32 hkFreeList::_calcBlockFree(Block* block)
{
	hkLocalBuffer<Element*> elements(int(block->m_numElements));

	hkUint8* start = block->m_elements;
	hkUint8* end = start + m_elementSize * block->m_numElements;

	int numFree = 0;
	Element** prev = &m_free;
	Element* cur = m_free;
	while (cur)
	{
		if ((hkUint8*)cur >= start && (hkUint8*)cur < end)
		{
			elements[numFree++] = cur;
			*prev = cur->m_next;
		}
		else
		{
			prev = &cur->m_next;
		}
		cur = cur->m_next;
	}

	if (m_top >= start && m_top < end)
	{
		const int numTopFree = int((m_blockEnd - m_top) / m_elementSize);
		if (numTopFree + numFree == int(block->m_numElements))
		{
			m_top = 0;
			m_blockEnd = 0;
			return true;
		}
	}
	else if (numFree == int(block->m_numElements))
	{
		return true;
	}

	if (numFree > 0)
	{
		hkAlgorithm::quickSort(&elements[0], numFree, hkFreeList_compareElements);
		Element* last = elements[0];
		for (int i = 1; i < numFree; i++)
		{
			Element* next = elements[i];
			last->m_next = next;
			last = next;
		}
		elements[numFree - 1]->m_next = m_free;
		m_free = elements[0];
	}
	return false;
}
