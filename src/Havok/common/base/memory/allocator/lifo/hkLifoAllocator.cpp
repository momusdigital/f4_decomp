// Functions of Havok/common/base/memory/allocator/lifo/hkLifoAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include "havok_base.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "shared/HashSlot.h"

// @f4 0x141506b70  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:40
namespace ns_hkLifoAllocator_ctor {
struct hkLifoAllocator;

struct hkLifoAllocator
{
    void* m0; // +0x0
    void* m_impl; // +0x8
    int m_slabSize; // +0x10
};

extern unsigned char hkLifoAllocator_vftable[];

hkLifoAllocator* hkLifoAllocator_ctor(hkLifoAllocator* apArg1, int slabSize)
{
    apArg1->m_impl = 0;
    apArg1->m_slabSize = slabSize;
    apArg1->m0 = hkLifoAllocator_vftable;
    return apArg1;
}
}   // namespace ns_hkLifoAllocator_ctor

// @f4 0x141506b90  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:46
namespace ns_hkLifoAllocator_init {
struct hkMemoryAllocator
{
    virtual void* unk00();
    virtual void* blockAlloc(uint32_t size);
};

struct Range
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Implementation
{
    uint64_t m_nonLifoFrees_m_data;
    uint32_t m_nonLifoFrees_m_size;
    uint32_t m_nonLifoFrees_m_capacityAndFlags;
    uint64_t m_slabPtrs_m_data;
    uint32_t m_slabPtrs_m_size;
    uint32_t m_slabPtrs_m_capacityAndFlags;
    uint32_t m_numExternalAllocations;
};

struct hkLifoAllocator
{
    uint64_t unk00;
    Implementation* m_impl;
    uint64_t unk10;
    uint64_t m_cur;
    uint64_t m_end;
    uint64_t m_firstNonLifoEnd;
    uint64_t m_cachedEmptySlab;
    uint64_t m_slabAllocator;
    uint64_t m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
    void init(uint64_t a, uint64_t b, hkMemoryAllocator* allocator);
};

void hkLifoAllocator::init(uint64_t slabAllocator, uint64_t largeAllocator, hkMemoryAllocator* internalAllocator)
{
    Implementation* buffer = (Implementation*)internalAllocator->blockAlloc(0x28);

    if (buffer != 0)
    {
        buffer->m_nonLifoFrees_m_data = 0;
        buffer->m_nonLifoFrees_m_size = 0;
        buffer->m_nonLifoFrees_m_capacityAndFlags = 0x80000000;
        buffer->m_slabPtrs_m_data = 0;
        buffer->m_slabPtrs_m_size = 0;
        buffer->m_slabPtrs_m_capacityAndFlags = 0x80000000;
        buffer->m_numExternalAllocations = 0;
    }
    else
    {
        buffer = 0;
    }

    m_slabAllocator = slabAllocator;
    m_largeAllocator = largeAllocator;
    m_impl = buffer;
    m_cur = 0;
    m_end = 0;
    m_firstNonLifoEnd = 0;
    m_cachedEmptySlab = 0;
    m_internalAllocator = internalAllocator;
}
}   // namespace ns_hkLifoAllocator_init

// @f4 0x141506c30  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:60
namespace ns_hkLifoAllocator_quit {
// src: PC_PDB_2019 0x141506c30


template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline void clearAndDeallocate(hkMemoryAllocator& a) {
        int cap = m_capacityAndFlags;
        m_size = 0;
        if (cap >= 0) {
            a.bufFree(m_data, (cap & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct Slab {
    void* m_a;
    void* m_b;
    void* m_c;
};

struct Implementation {
    hkArrayBase<Slab> m_slabs;
    hkArrayBase<void*> m_active;
    void* m_unk20;
};

class hkLifoAllocator {
public:
    void quit(hkMemoryAllocator* const allocators[3]);

    void* m_unk00;
    Implementation* m_impl;
    int m_slabSize;
    int m_pad14;
    void* m_cur;
    void* m_end;
    void* m_firstNonCachedSlab;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;
};

void hkLifoAllocator::quit(hkMemoryAllocator* const allocators[3]) {
    if (m_cur) {
        m_internalAllocator->blockFree(*m_impl->m_active.m_data, m_slabSize);
    }
    if (m_cachedEmptySlab) {
        m_internalAllocator->blockFree(m_cachedEmptySlab, m_slabSize);
    }
    Implementation* impl = m_impl;
    impl->m_active.clearAndDeallocate(*m_internalAllocator);
    impl = m_impl;
    impl->m_slabs.clearAndDeallocate(*m_internalAllocator);
    m_internalAllocator->blockFree(m_impl, sizeof(Implementation));
    m_impl = 0;
    if (allocators) {
        hkMemoryAllocator** out = const_cast<hkMemoryAllocator**>(allocators);
        out[0] = m_slabAllocator;
        out[1] = m_largeAllocator;
        out[2] = m_internalAllocator;
    }
}
}   // namespace ns_hkLifoAllocator_quit

// @f4 0x141506d40  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:94
namespace ns_hkLifoAllocator_blockAlloc {
class hkLifoAllocator
{
public:
    virtual void* blockAlloc(int numBytesIn);

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_impl;
    const int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x141506d40
void* hkLifoAllocator::blockAlloc(int numBytesIn)
{
    char* cur = (char*)m_cur;
    int aligned = (numBytesIn + 15) & ~15;
    char* newCur = cur + aligned;
    if (aligned > m_slabSize || newCur > m_end)
        return allocateFromNewSlab(aligned);
    m_cur = newCur;
    return cur;
}
}   // namespace ns_hkLifoAllocator_blockAlloc

// @f4 0x141506d80  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:99
namespace ns_hkLifoAllocator_blockFree {
struct hkLifoAllocator
{
    uint8_t unk00[0x10];
    int32_t m_slabSize;
    uint8_t unk14[0x18 - 0x14];
    void* m_cur;
    uint8_t unk20[0x28 - 0x20];
    void* m_firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(hkLifoAllocator* allocator, void* ptr, uint32_t size);

void hkLifoAllocator_blockFree(hkLifoAllocator* allocator, void* p, int numBytesIn)
{
    int32_t alignedSize = (int32_t)((numBytesIn + 0xF) & 0xFFFFFFF0);

    if ((int32_t)numBytesIn <= allocator->m_slabSize)
    {
        if ((char*)p + alignedSize == allocator->m_cur && allocator->m_firstNonLifoEnd != p)
        {
            allocator->m_cur = p;
            return;
        }
    }

    hkLifoAllocator_slowBlockFree(allocator, p, (uint32_t)alignedSize);
}
}   // namespace ns_hkLifoAllocator_blockFree

// @f4 0x141506dc0  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:104
namespace ns_hkLifoAllocator_bufAlloc {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc();
    virtual void* blockFree();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void* bufAlloc(int& reqNumBytesInOut);
    inline void* blockAlloc(int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        char* p = (char*)m_cur;
        char* next = p + rounded;
        if (rounded <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(rounded);
    }
protected:
    void* allocateFromNewSlab(int numBytes);
    void* m_impl;
    const int m_slabSize;
    void* m_cur;
    void* m_end;
};

// src: PC_PDB_2019 0x141506dc0
void* hkLifoAllocator::bufAlloc(int& reqNumBytesInOut)
{
    int numBytes = (reqNumBytesInOut + 15) & ~15;
    reqNumBytesInOut = numBytes;
    return blockAlloc(numBytes);
}
}   // namespace ns_hkLifoAllocator_bufAlloc

// @f4 0x141506e00  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:110
namespace ns_hkLifoAllocator_bufFree {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};

// src: PC_PDB_2019 0x141506e00
void hkLifoAllocator::bufFree(void* p, int numBytes) {
    fastBlockFree(p, numBytes);
}
}   // namespace ns_hkLifoAllocator_bufFree

// @f4 0x141506e40  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:115
namespace ns_hkLifoAllocator_bufRealloc {
class hkLifoAllocator {
public:
    virtual void unk00();
    virtual void* blockAlloc(uint32_t size);
    virtual void blockFree(void* base, uint32_t size);

    uint64_t m_impl;
    uint64_t field10;
    uint64_t m_cur;
    uint64_t m_end;
};

void hkMemUtil_memCpy(void* destination, const void* source, uint32_t size);

void* hkLifoAllocator_bufRealloc(hkLifoAllocator* allocator, void* pold, int oldNumBytes, uint32_t* reqNumBytesInOut)
{
    uint32_t alignedOffset = (oldNumBytes + 0xf) & 0xfffffff0;
    uint32_t alignedUsed = (*reqNumBytesInOut + 0xf) & 0xfffffff0;

    *reqNumBytesInOut = alignedUsed;

    int64_t offsetEnd = (int64_t)(int)alignedOffset + (int64_t)pold;
    if ((uint64_t)offsetEnd == allocator->m_cur &&
        (uint64_t)((int64_t)(int)alignedUsed + (int64_t)pold) <= allocator->m_end)
    {
        allocator->m_cur = (uint64_t)((int64_t)(int)alignedUsed + (int64_t)pold);
        return pold;
    }

    void* block = allocator->blockAlloc(alignedUsed);
    uint32_t copySize = *reqNumBytesInOut;
    if ((int)alignedOffset < (int)copySize)
        copySize = alignedOffset;
    hkMemUtil_memCpy(block, pold, copySize);
    allocator->blockFree(pold, alignedOffset);
    return block;
}
}   // namespace ns_hkLifoAllocator_bufRealloc

// @f4 0x141506f20  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:146
struct Checkpoint_506f20 {
    void* m_cur;
    void* m_next;
    int m_idx;
    int m_pad;
};

struct Impl_506f20 {
    hkArrayBase<Checkpoint_506f20> m_checkpoints;
    hkArrayBase<void*> m_activePointers;
    int m_numExternalAllocations;
};

struct Lifo {
    void* m_vtable;
    Impl_506f20* m_impl;
    int m_slabSize;
    int m_pad14;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
    void* m_cachedEmptySlab;
    hkMemoryAllocator* m_slabAllocator;
    hkMemoryAllocator* m_largeAllocator;
    hkMemoryAllocator* m_internalAllocator;

    void* hkLifoAllocator_allocateFromNewSlab(int nbytes);
};

void* Lifo::hkLifoAllocator_allocateFromNewSlab(int nbytes) {
    if (nbytes > m_slabSize) {
        m_impl->m_numExternalAllocations++;
        return m_largeAllocator->blockAlloc(nbytes);
    }
    void* slab;
    if (m_cachedEmptySlab) {
        slab = m_cachedEmptySlab;
        m_cachedEmptySlab = 0;
    } else {
        if (m_impl->m_activePointers.getSize() < 2) {
            slab = m_internalAllocator->blockAlloc(m_slabSize);
        } else {
            m_impl->m_numExternalAllocations++;
            slab = m_slabAllocator->blockAlloc(m_slabSize);
        }
    }
    if (m_impl->m_activePointers.getSize() != 0) {
        Checkpoint_506f20& cp = m_impl->m_checkpoints._expandOne(*m_internalAllocator);
        cp.m_next = slab;
        cp.m_cur = m_cur;
        cp.m_idx = m_impl->m_activePointers.getSize() - 1;
        m_firstNonLifoEnd = slab;
    }
    m_end = (char*)slab + m_slabSize;
    m_cur = (char*)slab + nbytes;
    m_impl->m_activePointers._pushBack(*m_internalAllocator, slab);
    return slab;
}

// @f4 0x141507190  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:301
namespace ns_hkLifoAllocator_slowBlockFree {
// src: PC_PDB_2019 0x141507190


struct Implementation
{
    uint64_t m_nonLifoFrees_m_data;
    uint64_t reserved1;
    uint64_t m_slabPtrs_m_data;
    uint64_t reserved3;
    uint32_t m_numExternalAllocations; // 0x20
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    Implementation* m_impl;            // 0x08
    const int m_slabSize;                  // 0x10
    void* m_cur;                           // 0x18
    void* m_end;                           // 0x20
    void* m_firstNonLifoEnd;               // 0x28
    void* m_cachedEmptySlab;               // 0x30
    hkMemoryAllocator* m_slabAllocator;    // 0x38
    hkMemoryAllocator* m_largeAllocator;   // 0x40
    hkMemoryAllocator* m_internalAllocator;// 0x48

    void slowBlockFree(void* p, int numBytesIn); // src: PC_PDB_2019 0x141507190
};

void hkLifoAllocator_popNonLifoFrees(hkLifoAllocator* allocator);                       // popNonLifoFrees
void hkLifoAllocator_insertNonLifoFree(hkLifoAllocator* allocator, void* p, int aligned); // insertNonLifoFree

void hkLifoAllocator::slowBlockFree(void* p, int numBytesIn)
{
    if (p == nullptr)
        return;

    if (numBytesIn <= m_slabSize)
    {
        int aligned = (numBytesIn + 15) & 0xfffffff0;
        if (static_cast<char*>(p) + aligned == m_cur)
        {
            m_cur = p;
            hkLifoAllocator_popNonLifoFrees(this);
        }
        else
        {
            hkLifoAllocator_insertNonLifoFree(this, p, aligned);
        }
    }
    else
    {
        --m_impl->m_numExternalAllocations;
        m_largeAllocator->blockFree(p, numBytesIn);
    }
}
}   // namespace ns_hkLifoAllocator_slowBlockFree

// @f4 0x1415071e0  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.cpp:240
namespace ns_hkLifoAllocator_insertNonLifoFree {
// src: PC_PDB_2019 0x1415071e0

struct hkLifoFreeBlock {
    void* m_start;
    void* m_end;
    int m_slabIndex;
    int m_pad;
};

struct hkLifoImpl {
    hkArrayBase<hkLifoFreeBlock> m_blocks;
    hkArrayBase<void*> m_sortedSlabs;
};

class hkLifoAllocatorAccess : public hkLifoAllocator {
public:
    void hkLifoAllocator_insertNonLifoFree(void* pstart, int nbytes);
};

// src: PC_PDB_2019 0x1415071e0
void hkLifoAllocatorAccess::hkLifoAllocator_insertNonLifoFree(void* pstart, int nbytes)
{
    int slabIndex = -1;
    for (int i = reinterpret_cast<hkLifoImpl*>(m_impl)->m_sortedSlabs.getSize() - 1; i >= 0; --i) {
        uintptr_t delta = (uintptr_t)pstart - (uintptr_t)reinterpret_cast<hkLifoImpl*>(m_impl)->m_sortedSlabs[i];
        if (delta < (uintptr_t)(intptr_t)m_slabSize) {
            slabIndex = i;
            break;
        }
    }

    void* pend = (char*)pstart + nbytes;
    int insertIndex = 0;
    for (int i = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.getSize() - 1; i >= 0; --i) {
        hkLifoFreeBlock& block = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks[i];
        if (block.m_slabIndex == slabIndex) {
            if (pstart == block.m_end) {
                block.m_end = pend;
                goto updateTail;
            }
            if (pend == block.m_start) {
                block.m_start = pstart;
                goto updateTail;
            }
            if (pstart > block.m_start) {
                insertIndex = i + 1;
                break;
            }
        } else if (block.m_slabIndex < slabIndex) {
            insertIndex = i + 1;
            break;
        }
    }

    {
        hkLifoFreeBlock* newBlock = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks._expandAt(*m_internalAllocator, insertIndex, 1);
        newBlock->m_start = pstart;
        newBlock->m_end = pend;
        newBlock->m_slabIndex = slabIndex;
    }

updateTail:
    if (reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.getSize() != 0) {
        m_firstNonLifoEnd = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.back().m_end;
    } else {
        m_firstNonLifoEnd = 0;
    }
}
}   // namespace ns_hkLifoAllocator_insertNonLifoFree

// @f4 0x141507530
void hkMemoryAllocator_dtor(void*);

void* hkLifoAllocator_scalar_deleting_dtor(void* apArg1)
{
    hkMemoryAllocator_dtor(apArg1);
    return apArg1;
}

// @f4 0x141507550  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_void_clearAndDeallocate_hkLifoAllocator {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc



// src: PC_PDB_2019 0x141507550
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
void hkArrayBase<void*>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_void_clearAndDeallocate_hkLifoAllocator

// @f4 0x1415075b0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hkLifoAllocator {
// src: PC_PDB_2019 0x1415075b0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void v2();
    virtual void bufAlloc();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkLifoAllocator

// @f4 0x141507600  Havok/common/base/container/array/hkarray.inl:418
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_expandAt {



namespace hkMemUtil
{
    void memMove(void* dest, const void* src, int numBytes);
}

namespace hkLifoAllocator
{
    namespace Implementation
    {
        struct NonLifoFree
        {
            void* start;
            void* end;
            int slabIndex;
        };
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    hkLifoAllocator::Implementation::NonLifoFree* _expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert);
};

// src: PC_PDB_2019 0x141507600
template <>
hkLifoAllocator::Implementation::NonLifoFree* hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert)
{
    typedef hkLifoAllocator::Implementation::NonLifoFree NonLifoFree;
    int oldSize = m_size;
    int newSize = oldSize + numtoinsert;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int numToMove = oldSize - index;
    if (newSize > capacity && (m_capacityAndFlags & 0x3fffffff) < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(NonLifoFree));
    }
    hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index, numToMove * sizeof(NonLifoFree));
    m_size = newSize;
    return m_data + index;
}
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_expandAt

// @f4 0x1415076b0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkLifoAllocator
{
	namespace Implementation
	{
		struct NonLifoFree
		{
			char m_pad[24];
		};
	}
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1415076b0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>;
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_expandOne

// @f4 0x141507700  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_void_pushBack_hkLifoAllocator {

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141507700
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<void*>::_pushBack(hkMemoryAllocator& alloc, void* const& t);
}   // namespace ns_hkArrayBase_void_pushBack_hkLifoAllocator

// @f4 0x141507750  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x1415077f0  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.h:48
int hkLifoAllocator_getAllocatedSize(__int64, __int64, int p)
{
    return p;
}

// @f4 0x141507800  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_void_getCapacity {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_void_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_void_getCapacity

// @f4 0x141507810  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_getCapacity {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_getCapacity

// @f4 0x141507820  Havok/common/base/memory/allocator/lifo/hkLifoAllocator.h:47
namespace ns_hkLifoAllocator_getMemoryStatistics {

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& u) const;
};

// src: PC_PDB_2019 0x141507820
void hkLifoAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& u) const
{
}
}   // namespace ns_hkLifoAllocator_getMemoryStatistics

// @f4 0x141507830  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_void_getSize {
// src: PC_PDB_2019 0x141507830  void hkArrayBase<void*>::popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_void_getSize

// @f4 0x141507840  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_getSize {
// src: PC_PDB_2019 0x141507840  int hkArrayBase<void*>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_getSize

// @f4 0x141507850  Havok/common/base/container/array/hkarray.inl:59
namespace ns_hkArrayBase_void_isEmpty {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkArrayBase_void_isEmpty(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m8 == 0);
    return apArg2;
}
}   // namespace ns_hkArrayBase_void_isEmpty

// @f4 0x141507860  Havok/common/base/container/array/hkarray.inl:266
namespace ns_hkArrayBase_void_popBack {
// src: PC_PDB_2019 0x141507860  hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::popBack
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace ns_hkArrayBase_void_popBack

// @f4 0x141507870  Havok/common/base/container/array/hkarray.inl:266
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_popBack {
// src: PC_PDB_2019 0x141507870  hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::popBack
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_popBack
