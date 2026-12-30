// Functions of Havok/common/base/memory/allocator/freelist/hkFreeList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include <Windows.h>
#include "shared/StackAlloc.h"
#include "shared/hkFixedArray.h"
#include "havok_base.h"

// @f4 0x1419e8d00  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:97
namespace ns_hkFreeList_ctor {
class hkMemoryAllocator;

class hkFreeList
{
public:
    hkFreeList(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator);
protected:
    void _init(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator);
};

// src: PC_PDB_2019 0x1419e8d00
hkFreeList::hkFreeList(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator)
{
    _init(elementSize, align, blockSize, elementAllocator, blockAllocator);
}
}   // namespace ns_hkFreeList_ctor

// @f4 0x1419e8d80  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:169
namespace ns_hkFreeList_init {
class hkFreeList;
class hkMemoryAllocator;

class hkFreeList
{
public:
    // src: PC_PDB_2019 0x1419e8dd0
    void freeAllMemory();
    // src: PC_PDB_2019 0x1419e8d80
    void init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator*, hkMemoryAllocator*);
protected:
    // src: PC_PDB_2019 0x1419e9870
    void _init(unsigned __int64, unsigned __int64, unsigned __int64, hkMemoryAllocator*, hkMemoryAllocator*);
};

// src: PC_PDB_2019 0x1419e8d80 (function name)
// src: PDB 1.10.155 (parameter names)
void hkFreeList::init(unsigned __int64 elementSize, unsigned __int64 align, unsigned __int64 blockSize, hkMemoryAllocator* elementAllocator, hkMemoryAllocator* blockAllocator)
{
    freeAllMemory();
    _init(elementSize, align, blockSize, elementAllocator, blockAllocator);
}
}   // namespace ns_hkFreeList_init

// @f4 0x1419e8dd0  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:277
namespace ns_hkFreeList_freeAllMemory {
struct hkFreeList;

struct hkFreeList
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    uint8_t pad30[0x10];
    void* m40; // +0x40
    void* m48; // +0x48
    uint8_t pad50[0x10];
    void* m60; // +0x60
    void* m68; // +0x68
    void freeAllMemory();
};

void hkFreeList_freeBlocks(hkFreeList*, void*);

void hkFreeList::freeAllMemory()
{
    hkFreeList_freeBlocks(this, m18);
    void* value = m20;
    m18 = 0;
    hkFreeList_freeBlocks(this, value);
    m20 = 0;
    m0 = 0;
    m28 = 0;
    m68 = 0;
    m60 = 0;
    m40 = 0;
    m48 = 0;
    m10 = 0;
}
}   // namespace ns_hkFreeList_freeAllMemory

// @f4 0x1419e8e30  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:923
void hkFreeList_freeAll(uint64_t *self)
{
  int64_t *value1;
  int64_t value2;
  uint64_t value3;

  self[0xd] = self[0xc];
  value1 = (int64_t *)self[3];
  if (value1 != (int64_t *)0x0) {
    *self = 0;
    value2 = *value1;
    while (value2 != 0) {
      value1 = (int64_t *)*value1;
      value2 = *value1;
    }
    *value1 = self[4];
    value3 = self[3];
    self[3] = 0;
    self[8] = 0;
    self[9] = 0;
    self[2] = 0;
    self[4] = value3;
  }
  return;
}

// @f4 0x1419e8e80  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:959
struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

struct Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

uint64_t hkFreeList_calculateBlockAllocatedSize(Source* source, uint64_t value);

void hkFreeList_getMemoryStatistics(Source* source, Result* result)
{
    result->unk00 = hkFreeList_calculateBlockAllocatedSize(source, source->unk20) + hkFreeList_calculateBlockAllocatedSize(source, source->unk18);
    uint64_t offset = source->unk68;
    uint64_t scale = source->unk08;
    uint64_t span = source->unk60;
    uint64_t product = scale * offset;
    result->unk18 = product;
    uint64_t remaining = span - offset;
    uint64_t scaledRemaining = remaining * source->unk08;
    result->unk08 = scaledRemaining;
    uint64_t finalScale = source->unk08;
    result->unk20 = product;
    result->unk28 = finalScale;
}

// @f4 0x1419e8f00  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:533
namespace ns_hkFreeList_findGarbage {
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

    int findGarbage();

protected:
    void _moveTopToFree();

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
    hk_size_t m_numFreeElements;
};

// hkAlgorithm::sortList<hkFreeList::Element>
hkFreeList::Element* hkAlgorithm_sortList_hkFreeList_Element(hkFreeList::Element* head);

hkFreeList::Block* _sortByAllocationAddress(hkFreeList::Block* blocks);

// src: PC_PDB_2019 0x1419e8f00
int hkFreeList::findGarbage()
{
    if (!m_activeBlocks)
    {
        return 0;
    }

    // Sort the blocks and the free elements by address, so they can be walked together
    m_activeBlocks = _sortByAllocationAddress(m_activeBlocks);
    _moveTopToFree();
    m_free = hkAlgorithm_sortList_hkFreeList_Element(m_free);

    // Dummy list heads, so the first block and element unlink like the rest
    Block activeBlocksHead;
    activeBlocksHead.m_next = m_activeBlocks;
    Element freeElementsHead;
    freeElementsHead.m_next = m_free;

    Block* prevBlock = &activeBlocksHead;
    Element* prevElement = &freeElementsHead;

    int numFreeBlocks = 0;
    Element* cur = freeElementsHead.m_next;
    Block* block = activeBlocksHead.m_next;
    while (block)
    {
        hkUint8* start = block->m_elements;
        hkUint8* end = start + block->m_numElements * m_elementSize;

        // Count how many consecutive free elements start the block
        while (start == (hkUint8*)cur && start < end)
        {
            cur = cur->m_next;
            start += m_elementSize;
        }

        if (start == end)
        {
            // Every element is free: move the block to the free block list, and drop its elements
            prevBlock->m_next = block->m_next;
            numFreeBlocks++;
            block->m_next = m_freeBlocks;
            m_freeBlocks = block;
            block = prevBlock->m_next;
            prevElement->m_next = cur;
        }
        else
        {
            // Skip the free elements that are in this block
            while (cur && (hkUint8*)cur < end)
            {
                cur = cur->m_next;
            }
            while (prevElement->m_next != cur)
            {
                prevElement = prevElement->m_next;
            }
            prevBlock = block;
            block = block->m_next;
        }
    }

    m_free = freeElementsHead.m_next;
    m_activeBlocks = activeBlocksHead.m_next;
    m_lastIncrementalBlock = nullptr;
    return numFreeBlocks;
}
}   // namespace ns_hkFreeList_findGarbage

// @f4 0x1419e9010  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:395
struct Item {
    Item* next;
};

struct Queue {
    uint64_t unk00;
    uint64_t unk08;
    Item** headSlot;
    Item* tail;
    Item* freeList;
};

int hkFreeList_calcBlockFree(Queue* queue, Item* item);

bool* hkFreeList_incrementalFindGarbage(Queue* queue, bool* empty, int maxCount, int* countOut)
{
    int count = 0;
    do {
        if (count >= maxCount)
            break;

        Item* item;
        if (queue->headSlot != 0) {
            item = *queue->headSlot;
            if (item == 0) {
                *countOut = count;
                *empty = true;
                queue->headSlot = 0;
                return empty;
            }
            if (hkFreeList_calcBlockFree(queue, item)) {
                *queue->headSlot = item->next;
                item->next = queue->freeList;
                queue->freeList = item;
            } else {
                queue->headSlot = &item->next;
            }
        } else {
            item = queue->tail;
            if (item == 0) {
                *countOut = count;
                *empty = true;
                queue->headSlot = 0;
                return empty;
            }
            if (hkFreeList_calcBlockFree(queue, item)) {
                queue->tail = item->next;
                item->next = queue->freeList;
                queue->freeList = item;
            } else {
                queue->headSlot = &item->next;
            }
        }
        ++count;
    } while (true);

    *countOut = count;
    *empty = queue->headSlot == 0;
    return empty;
}

// @f4 0x1419e9100  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:759
namespace ns_hkFreeList_freeAllFreeBlocks {
struct hkFreeList;

struct hkFreeList
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    void freeAllFreeBlocks();
};

void hkFreeList_freeBlocks(hkFreeList*, void*);

void hkFreeList::freeAllFreeBlocks()
{
    hkFreeList_freeBlocks(this, m20);
    m20 = 0;
}
}   // namespace ns_hkFreeList_freeAllFreeBlocks

// @f4 0x1419e9130  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:690
namespace ns_hkFreeList_addToSnapshot {
// Havok 2014.1 hkMemorySnapshot.h
class hkMemorySnapshot
{
	public:

		typedef int ProviderId;
		typedef int AllocationId;

		enum StatusBits
		{
			STATUS_OVERHEAD,
			STATUS_USED,
			STATUS_UNUSED,
		};
		typedef hkEnum<StatusBits,hkInt8> Status;

		AllocationId addItem(ProviderId id, Status status, const void* address, int size);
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

		void _moveTopToFree();

	public:

		int addToSnapshot(hkMemorySnapshot& snap, hkMemorySnapshot::Status usage, int parentId);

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

hkFreeList::Block* _sortByAllocationAddress( hkFreeList::Block* blocks );

// hkAlgorithm::sortList<hkFreeList::Element> (Havok 2014.1 hkSort.h), out-of-line copy the map does not name
hkFreeList::Element* hkAlgorithm_sortList_hkFreeList_Element( hkFreeList::Element* head );

// src: PC_PDB_2019 0x1419e9130
int hkFreeList::addToSnapshot(hkMemorySnapshot& snap, hkMemorySnapshot::Status usage, int parentId)
{
	const hkMemorySnapshot::Status freeStatus = (usage == hkMemorySnapshot::STATUS_USED) ? hkMemorySnapshot::Status(hkMemorySnapshot::STATUS_UNUSED) : usage;

	for (Block* block = m_freeBlocks; block; block = block->m_next)
	{
		hkUint8* end = block->m_elements + block->m_numElements * m_elementSize;
		for (hkUint8* p = block->m_elements; p < end; p += m_elementSize)
		{
			snap.addItem(parentId, freeStatus, p, int(m_elementSize));
		}
	}

	if (m_activeBlocks || m_free)
	{
		m_activeBlocks = _sortByAllocationAddress(m_activeBlocks);
		_moveTopToFree();
		m_free = hkAlgorithm_sortList_hkFreeList_Element(m_free);

		Element* curFree = m_free;
		for (Block* block = m_activeBlocks; block; block = block->m_next)
		{
			hkUint8* end = block->m_elements + block->m_numElements * m_elementSize;
			for (hkUint8* p = block->m_elements; p < end; p += m_elementSize)
			{
				if (p == (hkUint8*)curFree)
				{
					snap.addItem(parentId, freeStatus, p, int(m_elementSize));
					curFree = curFree->m_next;
				}
				else
				{
					snap.addItem(parentId, usage, p, int(m_elementSize));
				}
			}
		}
	}
	return 0;
}
}   // namespace ns_hkFreeList_addToSnapshot

// @f4 0x1419e92a0  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:642
namespace ns_hkFreeList_walkMemory {
class hkMemoryAllocator;

typedef unsigned char hkUint8;
typedef void (*hkMemoryWalkCallback)(void* start, unsigned __int64 size, bool allocated, int pool, void* param);

// src: PC_PDB_2019 (hkFreeList)
class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;                        // 00
    };

    struct Block
    {
        Block* m_next;                          // 00
        void* m_base;                           // 08
        hkUint8* m_start;                       // 10
        unsigned __int64 m_numElements;         // 18
    };

    void walkMemory(hkMemoryWalkCallback callback, int pool, void* param);

protected:
    void _walkMemoryBlockList(Block* block, hkMemoryWalkCallback callback, int pool, void* param);
    void _moveTopToFree();

    Element* m_free;                            // 00
    unsigned __int64 m_elementSize;             // 08
    Block* m_lastIncrementalBlock;              // 10
    Block* m_activeBlocks;                      // 18
    Block* m_freeBlocks;                        // 20
    unsigned __int64 m_blockSize;               // 28
    unsigned __int64 m_align;                   // 30
    unsigned __int64 m_numBlockElements;        // 38
    hkUint8* m_top;                             // 40
    hkUint8* m_blockEnd;                        // 48
    hkMemoryAllocator* m_elementAllocator;      // 50
    hkMemoryAllocator* m_blockAllocator;        // 58
    unsigned __int64 m_totalNumElements;        // 60
    unsigned __int64 m_numFreeElements;         // 68
};

hkFreeList::Block* _sortByAllocationAddress(hkFreeList::Block* blocks);

// hkAlgorithm::sortList<hkFreeList::Element> (template instance not bound in the symbol map, so called by address)
hkFreeList::Element* hkAlgorithm_sortList_hkFreeList_Element(hkFreeList::Element* head);

// src: PC_PDB_2019 0x1419e92a0 (Havok/Common/Base/Memory/Allocator/FreeList/hkFreeList.cpp)
// Reports every element of the free list to the callback: free blocks first, then each element of the active blocks,
// flagged allocated unless it is on the (address-sorted) free element list.
void hkFreeList::walkMemory(hkMemoryWalkCallback callback, int pool, void* param)
{
    _walkMemoryBlockList(m_freeBlocks, callback, pool, param);

    if (m_activeBlocks == 0 && m_free == 0)
        return;

    m_activeBlocks = _sortByAllocationAddress(m_activeBlocks);
    _moveTopToFree();
    m_free = hkAlgorithm_sortList_hkFreeList_Element(m_free);

    Element* freeElement = m_free;
    for (Block* block = m_activeBlocks; block; block = block->m_next)
    {
        hkUint8* cur = block->m_start;
        hkUint8* end = cur + m_elementSize * block->m_numElements;
        for (; cur < end; cur += m_elementSize)
        {
            if (cur == (void*)freeElement)
            {
                callback(cur, m_elementSize, false, pool, param);
                freeElement = freeElement->m_next;
            }
            else
            {
                callback(cur, m_elementSize, true, pool, param);
            }
        }
    }
}
}   // namespace ns_hkFreeList_walkMemory

// @f4 0x1419e93a0  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:916
void* hkFreeList_bestBlockSize(void* base, uint64_t index)
{
    if (index <= 0x10)
        return (uint8_t*)base + 0x20;
    return (uint8_t*)base + index + 0x10;
}

// @f4 0x1419e93c0  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:175
int hkFreeList_calcNumBlocks(uint64_t *blocks)
{
  int value1;

  value1 = 0;
  for (; blocks != (uint64_t *)0x0; blocks = (uint64_t *)*blocks) {
    value1 = value1 + 1;
  }
  return value1;
}

// @f4 0x1419e93f0  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:980
namespace ns_hkFreeList_getSortedBlockHeads {
void* hkAlgorithm_sortList_hkFreeList_Block(void* handle);

struct hkFreeList
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* first;
    void* second;
};

int32_t hkFreeList_getSortedBlockHeads(hkFreeList* holder, void** heads)
{
    holder->first = hkAlgorithm_sortList_hkFreeList_Block(holder->first);
    holder->second = hkAlgorithm_sortList_hkFreeList_Block(holder->second);

    int32_t count = 0;
    if (holder->first != 0) {
        heads[0] = holder->first;
        count = 1;
    }
    if (holder->second != 0) {
        heads[count] = holder->second;
        ++count;
    }
    return count;
}
}   // namespace ns_hkFreeList_getSortedBlockHeads

// @f4 0x1419e9450  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:767
namespace ns_hkFreeList_addSpace {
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

		static hk_size_t __cdecl bestBlockSize(hk_size_t elementSpace, hk_size_t align);

	protected:

		void* addSpace();

		void _addBlockElements(Block* block)
		{
			m_top = block->m_elements;
			m_blockEnd = block->m_elements + block->m_numElements * m_elementSize;
		}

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

// src: PC_PDB_2019 0x1419e9450
void* hkFreeList::addSpace()
{
	if (m_freeBlocks)
	{
		Block* block = m_freeBlocks;
		m_freeBlocks = block->m_next;

		_addBlockElements(block);

		block->m_next = m_activeBlocks;
		m_activeBlocks = block;

		m_numFreeElements--;

		void* data = m_top;
		m_top += m_elementSize;
		return data;
	}

	if (m_blockSize <= 0)
	{
		hk_size_t numElements = hkMath::max2(hk_size_t(1), hk_size_t(256) / m_elementSize);
		m_blockSize = bestBlockSize(m_elementSize * numElements, m_align);
	}

	Block* block;
	if (m_blockAllocator)
	{
		block = static_cast<Block*>(m_blockAllocator->blockAlloc(sizeof(Block)));
		if (!block)
		{
			return 0;
		}

		int size = int(m_blockSize);
		void* mem = m_elementAllocator->bufAlloc(size);
		if (!mem)
		{
			m_blockAllocator->blockFree(block, sizeof(Block));
			return 0;
		}

		block->m_elementsAlloc = static_cast<hkUint8*>(mem);

		// HK_NEXT_MULTIPLE_OF (Havok 2014.1 hkBaseDefs.h)
		hkUint8* start = (hkUint8*)( ((hk_size_t(mem)) + ((m_align)-1)) & (~((m_align)+(hk_size_t(mem))*0-1)) );

		if (start == mem && size == int(m_blockSize))
		{
			block->m_numElements = m_numBlockElements;
			block->m_elements = static_cast<hkUint8*>(mem);
		}
		else
		{
			hk_size_t numElements = (size - (start - static_cast<hkUint8*>(mem))) / m_elementSize;
			block->m_elements = start;
			block->m_numElements = numElements;
		}
	}
	else
	{
		int size = int(m_blockSize);
		void* mem = m_elementAllocator->bufAlloc(size);
		if (!mem)
		{
			return 0;
		}

		block = static_cast<Block*>(mem);

		// HK_NEXT_MULTIPLE_OF (Havok 2014.1 hkBaseDefs.h)
		hkUint8* start = (hkUint8*)( ((hk_size_t(block + 1)) + ((m_align)-1)) & (~((m_align)+(hk_size_t(block + 1))*0-1)) );
		block->m_elementsAlloc = 0;

		block->m_numElements = (size - (start - static_cast<hkUint8*>(mem))) / m_elementSize;
		block->m_elements = start;
	}

	_addBlockElements(block);

	block->m_next = m_activeBlocks;
	m_activeBlocks = block;

	m_totalNumElements += block->m_numElements;
	m_numFreeElements += block->m_numElements - 1;

	void* data = m_top;
	m_top += m_elementSize;
	return data;
}
}   // namespace ns_hkFreeList_addSpace

// @f4 0x1419e9630  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:461
int64_t hkFreeList_calcNumFreeElements(uint64_t *self)
{
  uint64_t *value1;
  int64_t value2;

  value2 = 0;
  for (value1 = (uint64_t *)*self; value1 != (uint64_t *)0x0; value1 = (uint64_t *)*value1)
  {
    value2 = value2 + 1;
  }
  value2 = value2 + (uint64_t)(self[9] - self[8]) / (uint64_t)self[1];
  for (value1 = (uint64_t *)self[4]; value1 != (uint64_t *)0x0;
      value1 = (uint64_t *)*value1) {
    value2 = value2 + value1[3];
  }
  return value2;
}

// @f4 0x1419e9690  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:528
namespace ns_hkFreeList_calcTotalNumElements {
// src: PC_PDB_2019 0x1419e9690
// hkFreeList::_calcTotalNumElements
// Returns the number of elements held by the free list: the elements of its
// free blocks plus the elements of its active blocks.

class hkFreeList
{
public:
    struct Element;
    struct Block;

protected:
    unsigned __int64 _calcTotalNumElements() const;

    static unsigned __int64 _calcTotalNumElements(Block* block);

private:
    Element* m_free;                  // 0x00
    unsigned __int64 m_elementSize;   // 0x08
    Block* m_lastIncrementalBlock;    // 0x10
    Block* m_activeBlocks;            // 0x18
    Block* m_freeBlocks;              // 0x20
};

unsigned __int64 hkFreeList::_calcTotalNumElements() const
{
    return _calcTotalNumElements(m_freeBlocks) + _calcTotalNumElements(m_activeBlocks);
}
}   // namespace ns_hkFreeList_calcTotalNumElements

// @f4 0x1419e96d0  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:486
int64_t hkFreeList_calcTotalNumElements(uint64_t *cur)
{
  int64_t value1;

  value1 = 0;
  for (; cur != (uint64_t *)0x0; cur = (uint64_t *)*cur) {
    value1 = value1 + cur[3];
  }
  return value1;
}

// @f4 0x1419e9700  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:243
namespace ns_hkFreeList_freeBlocks {

class hkFreeList
{
public:
    struct Block
    {
        Block* m_next;
        void* m_memory;
        void* m_pad10;
        unsigned __int64 m_numElements;
    };
    char pad[0x28];
    int m_blockSize;                        // +0x28
    char pad2c[0x24];
    hkMemoryAllocator* m_elementAllocator;  // +0x50
    hkMemoryAllocator* m_blockAllocator;    // +0x58
    unsigned __int64 m_totalNumElements;    // +0x60
    unsigned __int64 m_numFreeElements;     // +0x68
protected:
    int _freeBlocks(Block* cur);
};

int hkFreeList::_freeBlocks(Block* cur)
{
    int num = 0;
    while (cur)
    {
        m_totalNumElements -= cur->m_numElements;
        m_numFreeElements -= cur->m_numElements;
        num++;
        Block* next = cur->m_next;
        if (m_blockAllocator)
        {
            m_elementAllocator->bufFree(cur->m_memory, m_blockSize);
            m_blockAllocator->blockFree(cur, sizeof(Block));
        }
        else
        {
            m_elementAllocator->bufFree(cur, m_blockSize);
        }
        cur = next;
    }
    return num;
}
}   // namespace ns_hkFreeList_freeBlocks

// @f4 0x1419e97b0  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:497
namespace ns_hkFreeList_calculateBlockAllocatedSize {

class hkFreeList
{
public:
	struct Block
	{
		Block* m_next;       // 00
		char* m_start;       // 08
		uint64_t m_lastIncrementalBlock;      // 10
		uint64_t m_activeBlocks;      // 18
	};

	size_t _calculateBlockAllocatedSize(Block* cur) const;

	uint8_t unk00[0x28];
	int m_blockSize;                        // 28
	uint8_t unk2C[0x24];
	hkMemoryAllocator* m_elementAllocator;  // 50
	hkMemoryAllocator* m_blockAllocator;    // 58
};

// src: PC_PDB_2019 0x1419e97b0
size_t hkFreeList::_calculateBlockAllocatedSize(Block* cur) const
{
	size_t total = 0;
	if (m_blockAllocator) {
		for (; cur; cur = cur->m_next) {
			total += m_blockAllocator->getAllocatedSize(cur, sizeof(Block));
			total += m_elementAllocator->getAllocatedSize(cur->m_start, m_blockSize);
		}
	} else {
		for (; cur; cur = cur->m_next)
			total += m_elementAllocator->getAllocatedSize(cur, m_blockSize);
	}
	return total;
}
}   // namespace ns_hkFreeList_calculateBlockAllocatedSize

// @f4 0x1419e9870  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:121
namespace ns_hkFreeList_init_2 {
class hkMemoryAllocator;
extern DWORD hkMemoryRouter_s_memoryRouter;

struct hkFreeList
{
    uint64_t unk00;
    uint64_t alignment;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* tlsValue;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
};

void hkFreeList_init(hkFreeList* allocator, uint64_t elementSize, uint64_t end, uint64_t blockSize, hkMemoryAllocator* elementAllocator, uint64_t blockAllocator)
{
    void* tls = elementAllocator;
    if (tls == 0) {
        tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        tls = *(void**)((uint8_t*)tls + 0x58);
    }

    allocator->tlsValue = tls;
    allocator->unk00 = 0;
    allocator->unk18 = 0;
    allocator->unk20 = 0;
    allocator->unk58 = blockAllocator;
    allocator->unk28 = blockSize;
    allocator->unk30 = end;
    allocator->unk40 = 0;
    allocator->unk48 = 0;
    allocator->unk68 = 0;
    allocator->unk60 = 0;
    allocator->unk10 = 0;

    uint64_t align = end;
    if (elementSize < end) {
        align = end;
    } else {
        align = (elementSize + end - 1) & ~(end - 1);
    }

    allocator->alignment = align;
    allocator->unk38 = blockSize / align;
}
}   // namespace ns_hkFreeList_init_2

// @f4 0x1419e9920  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:625
struct RangeNode {
    RangeNode* next;
    uint8_t pad[8];
    uint8_t* begin;
    uint64_t count;
};

struct RangeList {
    uint8_t pad[8];
    uint64_t stride;
};

void hkFreeList_walkMemoryBlockList(RangeList* list, RangeNode* node, void (*callback)(uint8_t*, uint64_t, int, int, void*), int arg4, void* arg5)
{
    if (!node)
        return;

    uint64_t stride = list->stride;
    do
    {
        uint8_t* begin = node->begin;
        uint8_t* end = begin + node->count * stride;
        while (begin < end)
        {
            callback(begin, stride, 0, arg4, arg5);
            stride = list->stride;
            begin += stride;
        }
        node = node->next;
    } while (node);
}

// @f4 0x1419e99d0  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:186


class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };

    struct Block
    {
        Block* m_next;              // 0x00
        void* m_pad08;              // 0x08
        unsigned char* m_start;     // 0x10
        unsigned __int64 m_numElements; // 0x18
    };

    hkBool _checkFreeBlocks();

protected:
    unsigned __int64 _calcNumFreeElements() const;
    unsigned __int64 _calcTotalNumElements() const;

public:

    Element* m_free;                        // 0x00
    unsigned __int64 m_elementSize;         // 0x08
    Block* m_lastIncrementalBlock;          // 0x10
    Block* m_activeBlocks;                  // 0x18
    Block* m_freeBlocks;                    // 0x20
    unsigned __int64 m_blockSize;           // 0x28
    unsigned __int64 m_align;               // 0x30
    unsigned __int64 m_numBlockElements;    // 0x38
    unsigned char* m_top;                   // 0x40
    unsigned char* m_blockEnd;              // 0x48
    hkMemoryAllocator* m_elementAllocator;  // 0x50
    hkMemoryAllocator* m_blockAllocator;    // 0x58
    unsigned __int64 m_totalNumElements;    // 0x60
    unsigned __int64 m_numFreeElements;     // 0x68
};

// src: PC_PDB_2019 0x1419e99d0
hkBool hkFreeList::_checkFreeBlocks()
{
    if (_calcNumFreeElements() != m_numFreeElements)
        return false;
    if (_calcTotalNumElements() != m_totalNumElements)
        return false;

    Element* cur = m_free;
    while (cur)
    {
        unsigned __int64 addr = (unsigned __int64)cur;
        if ((addr & (m_align - 1)) != 0)
            return false;

        Block* block = m_activeBlocks;
        while (block)
        {
            unsigned __int64 start = (unsigned __int64)block->m_start;
            if (addr >= start && addr < start + block->m_numElements * m_elementSize)
                break;
            block = block->m_next;
        }
        if (!block)
            return false;

        unsigned __int64 offset = addr - (unsigned __int64)block->m_start;
        if (offset % m_elementSize != 0)
            return false;

        cur = cur->m_next;
    }
    return true;
}

// @f4 0x1419e9c50  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:375
struct FreeList
{
    void* head;
    uint64_t stride;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t cursor;
    uint64_t limit;
};

void hkFreeList_moveTopToFree(FreeList* list)
{
    uint64_t cursor = list->cursor;
    void* head = list->head;

    if (cursor < list->limit)
    {
        do
        {
            *(void**)cursor = head;
            head = (void*)cursor;
            cursor += list->stride;
        } while (cursor < list->limit);
    }

    list->head = head;
    list->limit = 0;
    list->cursor = 0;
}

// @f4 0x1419e9c90  Havok/common/base/memory/allocator/freelist/hkFreeList.cpp:16
namespace ns_sortByAllocationAddress {
class hkFreeList
{
public:
    struct Block
    {
        Block* m_next;
        unsigned char* m_elementsAlloc;
        unsigned char* m_elements;
        unsigned __int64 m_numElements;
    };
};

// src: PC_PDB_2019 0x1419e9c90
hkFreeList::Block* _sortByAllocationAddress(hkFreeList::Block* headPtr)
{
    if (!headPtr)
        return 0;

    hkFreeList::Block preHead;

    int insize = 1;
    hkFreeList::Block* p = headPtr;
    for (;;)
    {
        int nmerges = 0;
        preHead.m_next = 0;
        hkFreeList::Block* tail = &preHead;
        while (p)
        {
            ++nmerges;
            hkFreeList::Block* q = p;
            int psize = 0;
            while (psize < insize && q)
            {
                q = q->m_next;
                ++psize;
            }
            int qsize = insize;
            while (psize > 0 && qsize > 0 && q)
            {
                hkFreeList::Block* e;
                if (p->m_elementsAlloc <= q->m_elementsAlloc)
                {
                    e = p; p = p->m_next; --psize;
                }
                else
                {
                    e = q; q = q->m_next; --qsize;
                }
                tail->m_next = e;
                tail = e;
            }
            while (psize > 0)
            {
                tail->m_next = p;
                tail = p;
                p = p->m_next;
                --psize;
            }
            while (qsize > 0 && q)
            {
                tail->m_next = q;
                tail = q;
                q = q->m_next;
                --qsize;
            }
            p = q;
        }
        tail->m_next = 0;
        if (nmerges <= 1)
            return preHead.m_next;
        insize *= 2;
        p = preHead.m_next;
    }
}
}   // namespace ns_sortByAllocationAddress

// @f4 0x1419e9d90  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkFreeList_Element {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1419e9d90)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc* self, int size);

void* hkAllocateStack_hkFreeList_Element(int n, const char*) {
    StackAlloc* s = reinterpret_cast<StackAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace ns_hkAllocateStack_hkFreeList_Element

// @f4 0x1419e9de0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkFreeList_Element {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1419e9de0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct hkLifoAllocator {
    uint64_t f0[2];
    int m_slabSize;
    int f14;
    char* m_cur;
    char* m_end;
    void* m_firstNonLifoEnd;
};

extern "C" void hkLifoAllocator_slowBlockFree(hkLifoAllocator* self, void* ptr, int size);

void hkDeallocateStack_hkFreeList_Element(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    hkLifoAllocator* s = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->m_slabSize && (static_cast<char*>(ptr) + aligned) == s->m_cur && s->m_firstNonLifoEnd != ptr) {
        s->m_cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace ns_hkDeallocateStack_hkFreeList_Element

// @f4 0x1419e9e70  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkFreeList {
// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h and hkSort.inl,
// Common/Base/Memory/Allocator/FreeList/hkFreeList.h, Common/Base/Types/hkBaseTypes.h


class hkFreeList
{
public:
    struct Element
    {
        Element* m_next;
    };
};

namespace hkAlgorithm
{
    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i, j;
        __declspec(align(16)) T str;
    begin:
        i = h;
        j = d;

        str = pArr[(d + h) >> 1];

        do
        {
            while (cmpLess(pArr[j], str))
            {
                j++;
            }
            while (cmpLess(str, pArr[i]))
            {
                i--;
            }

            if (i >= j)
            {
                if (i != j)
                {
                    __declspec(align(16)) T zal;
                    T& pi = pArr[i];
                    T& pj = pArr[j];
                    zal = pi;
                    pi = pj;
                    pj = zal;
                }

                i--;
                j++;
            }
        } while (j <= i);

        if (d < i)
        {
            quickSortRecursive(pArr, d, i, cmpLess);
        }

        if (j < h)
        {
            d = j;
            goto begin;
        }
    }
}

// src: f4decomp symbol map (the target's own decorated name: this instantiation)
template void hkAlgorithm::quickSortRecursive<hkFreeList::Element*, hkBool (*)(const hkFreeList::Element*, const hkFreeList::Element*)>(
    hkFreeList::Element** pArr, int d, int h, hkBool (*cmpLess)(const hkFreeList::Element*, const hkFreeList::Element*));
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkFreeList

// @f4 0x1419ea030  Havok/common/base/algorithm/sort/hkSort.h:243
namespace ns_hkAlgorithm_sortList_hkFreeList_Block {
void hkAlgorithm_sortList();

void hkAlgorithm_sortList_hkFreeList_Block(void)
{
    hkAlgorithm_sortList();
    return;
}
}   // namespace ns_hkAlgorithm_sortList_hkFreeList_Block

// @f4 0x1419ea040  Havok/common/base/algorithm/sort/hkSort.h:243
void hkAlgorithm_sortList();

void hkAlgorithm_sortList_hkFreeList_Element(void)
{
    hkAlgorithm_sortList();
    return;
}

// @f4 0x1419ea050  Havok/common/base/types/hkBaseTypes.h:753
namespace ns_hkEnum_hkMemorySnapshot_StatusBits_signed_char_ctor {
// src: PC_PDB_2019 0x1419ea050
//
// hkEnum<enum hkMemorySnapshot::StatusBits, signed char>::hkEnum
// Stores the enum value into the single-byte storage field and returns this.

namespace hkMemorySnapshot {
    enum StatusBits : signed char {
        STATUS_NONE = 0
    };
}

struct hkEnumStorage {
    char m_storage;
};

hkEnumStorage* hkEnum_hkMemorySnapshot_StatusBits_signed_char_ctor(hkEnumStorage* self, hkMemorySnapshot::StatusBits e) {
    self->m_storage = static_cast<char>(e);
    return self;
}
}   // namespace ns_hkEnum_hkMemorySnapshot_StatusBits_signed_char_ctor

// @f4 0x1419ea060  Havok/common/base/container/localarray/hklocalbuffer.h:43
// src: PC_PDB_2019 0x1419ea060  hkFixedArray<hkFreeList::Element*>::hkFixedArray<hkFreeList::Element*>()
struct hkFixedArray_hkFreeList_Element_ctor
{
    hkFixedArray_hkFreeList_Element_ctor();
};

hkFixedArray_hkFreeList_Element_ctor::hkFixedArray_hkFreeList_Element_ctor()
{
}

// @f4 0x1419ea070  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkFreeList_Element_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

class hkFreeList { public: struct Element; };

// src: PC_PDB_2019 0x1419ea070
template <>
hkLocalBuffer<hkFreeList::Element*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkFreeList::Element*)) + 127) & ~127;
    m_data = reinterpret_cast<hkFreeList::Element**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkFreeList_Element_ctor

// @f4 0x1419ea0e0  Havok/common/base/container/localarray/hklocalbuffer.h:76
namespace ns_hkLocalBuffer_hkFreeList_Element_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1419ea0e0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem>;
}   // namespace ns_hkLocalBuffer_hkFreeList_Element_dtor

// @f4 0x1419ea1b0  Havok/common/base/memory/allocator/freelist/hkFreeList.h:176
bool* hkFreeList_compareElements(bool* result, uint64_t left, uint64_t right)
{
    *result = left < right;
    return result;
}
