// Functions of Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "shared/hkBlockStreamBase.h"
#include "havok_base.h"
#include "fields/hkFixedBlockStreamAllocator.h"
#include "types/hkBlockStreamAllocator.h"

// @f4 0x1419bf150  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:208
namespace ns_hkFixedBlockStreamAllocator_blockFreeBatch {

// src: reasoned from the native lock and the fixed allocator's member layout
class __declspec(align(16)) hkCriticalSection
{
public:
    CRITICAL_SECTION m_section;
};


// src: reasoned from the per-thread command buffer and its memory size counter
class hkMonitorStream
{
public:
    struct AddValueCommand
    {
        const char* m_command;
        float m_value;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// src: reasoned from the thread-local monitor stream lookup
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// src: PC_PDB_2019 (fixed allocator class and member layout)
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
    virtual void blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks);

private:
    hkCriticalSection m_criticalSection;
    hkBlockStreamBase::Block* m_blocks;
    hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator> m_freeList;
    int m_capacity;
    int m_minFreeListSize;
    hkBool m_dontDeallocate;
    hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf150
void hkFixedBlockStreamAllocator::blockFreeBatch(hkBlockStreamBase::Block** blocks, int nblocks)
{
    if (nblocks == 0)
        return;

    EnterCriticalSection(&m_criticalSection.m_section);

    // Q14: Walk the input with a pointer and count.
    for (int i = 0; i < nblocks; ++i, ++blocks)
    {
        hkBlockStreamBase::Block* block = *blocks;
        if (block)
            m_freeList.pushBackUnchecked(block);
    }

    if (m_enableAllocationTimerInfo)
    {
        hkMonitorStream& stream = *hkMonitorStream_m_instance.getData();
        if (stream.m_end < stream.m_capacityMinus16)
        {
            hkMonitorStream::AddValueCommand* __restrict command =
                reinterpret_cast<hkMonitorStream::AddValueCommand*>(stream.m_end);
            // Q14: Keep the command payload separate from the stream and allocator.
            command->m_command = "MiMemSizeUsed";
            command->m_value = static_cast<float>(getBytesUsed());
            stream.m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    LeaveCriticalSection(&m_criticalSection.m_section);
}
}   // namespace ns_hkFixedBlockStreamAllocator_blockFreeBatch

// @f4 0x1419bf220  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:117
namespace ns_hkFixedBlockStreamAllocator_getBytesUsed {
struct hkFixedBlockStreamAllocator {
    uint8_t unk00[0x50];
    uint32_t m_freeList_m_size;
    uint32_t m_freeList_m_capacityAndFlags;
    uint32_t m_capacity;
};

uint64_t hkFixedBlockStreamAllocator_getBytesUsed(const hkFixedBlockStreamAllocator* obj)
{
    return (uint64_t)(uint32_t)(obj->m_capacity - obj->m_freeList_m_size) << 12;
}
}   // namespace ns_hkFixedBlockStreamAllocator_getBytesUsed

// @f4 0x1419bf240  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:123
namespace ns_hkFixedBlockStreamAllocator_getMaxBytesUsed {
struct hkFixedBlockStreamAllocator {
    uint8_t unk00[0x58];
    int m_capacity;
    int m_minFreeListSize;
};

uint64_t hkFixedBlockStreamAllocator_getMaxBytesUsed(const hkFixedBlockStreamAllocator* obj)
{
    return (uint64_t)(uint32_t)(obj->m_capacity - obj->m_minFreeListSize) << 12;
}
}   // namespace ns_hkFixedBlockStreamAllocator_getMaxBytesUsed

// @f4 0x1419bf260  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:112
namespace ns_hkFixedBlockStreamAllocator_getCapacity {
// Block-stream allocator with fixed-size blocks.  // src: PDB 1.10.155
struct hkFixedBlockStreamAllocator  // src: PC_PDB_2019 0x1419bf260
{
    virtual unsigned __int64 getCapacity() const;  // src: PC_PDB_2019 0x1419bf260
    char pad[0x50];
    int m_capacity;  // src: PDB 1.10.155
};

unsigned __int64 hkFixedBlockStreamAllocator::getCapacity() const  // src: PC_PDB_2019 0x1419bf260
{
    return (unsigned __int64)(unsigned int)m_capacity << 12;
}
}   // namespace ns_hkFixedBlockStreamAllocator_getCapacity

// @f4 0x1419bf270  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:43
namespace ns_hkFixedBlockStreamAllocator_init {
// Windows critical section (the kit has no windows.h)
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
protected:
	_RTL_CRITICAL_SECTION m_section;
};


// Havok 2014.1 hkBlockStreamBaseBlock.h
namespace hkBlockStreamBase
{
	class Stream;

	struct Block
	{
		enum
		{
			BLOCK_TOTAL_SIZE = 1024*4,
			BLOCK_HEADER_SIZE = 32,
			BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
			BLOCK_ALIGNMENT = 128,
		};

	protected:
		__declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;

	public:
		int m_blockIndexInStream;
		Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		Stream* m_blockStream;
		__declspec(align(16)) hkUchar m_data[BLOCK_DATA_SIZE];
	};
}


// Havok 2014.1 hkFixedBlockStreamAllocator.h
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
	typedef hkBlockStreamBase::Block Block;

	void init(int byteSize);

private:
	void rebuildFreelist();

public:
	mutable hkCriticalSection m_criticalSection;
	__declspec(align(16)) Block* m_blocks;
	hkArray<Block*> m_freeList;
	int m_capacity;
	int m_minFreeListSize;
	hkBool m_dontDeallocate;
	hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf270
void hkFixedBlockStreamAllocator::init(int byteSize)
{
	m_capacity = int(byteSize / sizeof(Block));
	m_dontDeallocate = false;
	m_blocks = hkAlignedAllocate<Block>(Block::BLOCK_ALIGNMENT, m_capacity, 0);
	rebuildFreelist();
}
}   // namespace ns_hkFixedBlockStreamAllocator_init

// @f4 0x1419bf310  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:99
namespace ns_hkFixedBlockStreamAllocator_clear {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkFixedBlockStreamAllocator_clear(int64_t self)
{
  uint64_t blocks;
  int64_t value2;

  if (((fields::hkFixedBlockStreamAllocator *)self)->m_dontDeallocate_m_bool == '\0') {
    blocks = *(uint64_t *)&((fields::hkFixedBlockStreamAllocator *)self)->m_blocks;
    value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value2 + 0x58)), (uint64_t)(blocks));
  }
  *(uint8_t *)&((fields::hkFixedBlockStreamAllocator *)self)->m_dontDeallocate_m_bool = 1;
  *(uint32_t *)&((fields::hkFixedBlockStreamAllocator *)self)->m_freeList_m_size = 0;
  *(uint32_t *)&((fields::hkFixedBlockStreamAllocator *)self)->m_capacity = 0;
  *(uint64_t *)&((fields::hkFixedBlockStreamAllocator *)self)->m_blocks = 0;
  return;
}
}   // namespace ns_hkFixedBlockStreamAllocator_clear

// @f4 0x1419bf370  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:90
namespace ns_hkFixedBlockStreamAllocator_freeAllRemainingAllocations {
struct hkFixedBlockStreamAllocator {
    char pad00[0x50];
    uint32_t m_freeList_m_size;
    uint32_t m_freeList_m_capacityAndFlags;
    uint32_t m_capacity;
};

void hkFixedBlockStreamAllocator_rebuildFreelist(hkFixedBlockStreamAllocator* object);

void hkFixedBlockStreamAllocator_freeAllRemainingAllocations(hkFixedBlockStreamAllocator* object)
{
    uint32_t value = object->m_capacity;
    if (object->m_freeList_m_size != value)
        hkFixedBlockStreamAllocator_rebuildFreelist(object);
}
}   // namespace ns_hkFixedBlockStreamAllocator_freeAllRemainingAllocations

// @f4 0x1419bf390  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:31
namespace ns_hkFixedBlockStreamAllocator_ctor {
struct hkFixedBlockStreamAllocator;

struct hkFixedBlockStreamAllocator
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x2f];
    void* m_blocks; // +0x40
    void* m_freeList_m_data; // +0x48
    int m_freeList_m_size; // +0x50
    unsigned int m_freeList_m_capacityAndFlags; // +0x54
    int m_capacity; // +0x58
    uint8_t pad5c[0x4];
    unsigned short m60; // +0x60
};

extern unsigned char hkFixedBlockStreamAllocator_vftable[];
void hkCriticalSection_ctor(void*, int);
void hkFixedBlockStreamAllocator_init(void*, int);

void* hkFixedBlockStreamAllocator_ctor(hkFixedBlockStreamAllocator* apArg1, int allocSize)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkFixedBlockStreamAllocator_vftable;
    hkCriticalSection_ctor(&apArg1->m10, 0xfa0);
    apArg1->m_freeList_m_capacityAndFlags = 0x80000000;
    apArg1->m_freeList_m_data = 0;
    apArg1->m_freeList_m_size = 0;
    apArg1->m_capacity = 0;
    apArg1->m60 = 0;
    apArg1->m_blocks = 0;
    if (allocSize != 0)
    {
        hkFixedBlockStreamAllocator_init(apArg1, allocSize);
    }
    return apArg1;
}
}   // namespace ns_hkFixedBlockStreamAllocator_ctor

// @f4 0x1419bf400  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:84
namespace ns_hkFixedBlockStreamAllocator_dtor {
struct hkFixedBlockStreamAllocator;
struct hkMemoryAllocator;

struct hkFixedBlockStreamAllocator
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x37];
    void* m_freeList_m_data; // +0x48
    int m_freeList_m_size; // +0x50
    int m_freeList_m_capacityAndFlags; // +0x54
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkFixedBlockStreamAllocator_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void*);
void hkFixedBlockStreamAllocator_clear(hkFixedBlockStreamAllocator*);

void* hkFixedBlockStreamAllocator_dtor(hkFixedBlockStreamAllocator* apArg1)
{
    apArg1->m0 = hkFixedBlockStreamAllocator_vftable;
    hkFixedBlockStreamAllocator_clear(apArg1);
    int value2 = apArg1->m_freeList_m_capacityAndFlags;
    apArg1->m_freeList_m_size = 0;
    if (value2 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_freeList_m_data, (value2 & 0x3fffffff) * 8);
    }
    apArg1->m_freeList_m_data = 0;
    apArg1->m_freeList_m_capacityAndFlags = 0x80000000;
    DeleteCriticalSection(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkFixedBlockStreamAllocator_dtor

// @f4 0x1419bf480  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:129
namespace ns_hkFixedBlockStreamAllocator_getMemoryStatistics {
namespace hkMemoryAllocator {
struct MemoryStatistics
{
    int64_t m_allocated;
    int64_t m_inUse;
    int64_t m_peakInUse;
    int64_t m_available;
    int64_t m_totalAvailable;
    int64_t m_largestBlock;
};
}

class hkFixedBlockStreamAllocator
{
public:
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void blockAllocBatch(); virtual void blockFreeBatch();
    virtual int getSize6() const;
    virtual int getSize7() const;
    virtual int getSize8() const;
    virtual void freeAllRemainingAllocations();
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const;
};

// src: PC_PDB_2019 0x1419bf480
void hkFixedBlockStreamAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const
{
    statsOut.m_allocated = getSize8();
    statsOut.m_inUse = getSize6();
    statsOut.m_peakInUse = getSize7();
    statsOut.m_available = statsOut.m_allocated - getSize6();
    statsOut.m_totalAvailable = statsOut.m_available;
    statsOut.m_largestBlock = 0x1000;
}
}   // namespace ns_hkFixedBlockStreamAllocator_getMemoryStatistics

// @f4 0x1419bf4f0  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.cpp:69
namespace ns_hkFixedBlockStreamAllocator_rebuildFreelist {
// Windows critical section (the kit has no windows.h)
class _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};

// Havok 2014.1 hkCriticalSection.h
class hkCriticalSection
{
protected:
	_RTL_CRITICAL_SECTION m_section;
};


// Havok 2014.1 hkBlockStreamBaseBlock.h
namespace hkBlockStreamBase
{
	class Stream;

	struct Block
	{
		enum
		{
			BLOCK_TOTAL_SIZE = 1024*4,
			BLOCK_HEADER_SIZE = 32,
			BLOCK_DATA_SIZE = BLOCK_TOTAL_SIZE - BLOCK_HEADER_SIZE,
			BLOCK_ALIGNMENT = 128,
		};

	protected:
		__declspec(align(16)) hkUint32 m_numElementsAndBytesUsed;

	public:
		int m_blockIndexInStream;
		Block* m_next;
		hkBlockStreamAllocator* m_allocator;
		Stream* m_blockStream;
		__declspec(align(16)) hkUchar m_data[BLOCK_DATA_SIZE];
	};
}


// Havok 2014.1 hkFixedBlockStreamAllocator.h
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
	typedef hkBlockStreamBase::Block Block;

private:
	void rebuildFreelist();

public:
	mutable hkCriticalSection m_criticalSection;
	__declspec(align(16)) Block* m_blocks;
	hkArray<Block*> m_freeList;
	int m_capacity;
	int m_minFreeListSize;
	hkBool m_dontDeallocate;
	hkBool m_enableAllocationTimerInfo;
};

// src: PC_PDB_2019 0x1419bf4f0
void hkFixedBlockStreamAllocator::rebuildFreelist()
{
	m_freeList.setSize(m_capacity);
	int j = 0;
	for (int i = m_capacity - 1; i >= 0; i--)
	{
		Block* block = &m_blocks[i];
		block->m_allocator = this;
		m_freeList[j++] = block;
	}
	m_minFreeListSize = m_freeList.getSize();
}
}   // namespace ns_hkFixedBlockStreamAllocator_rebuildFreelist

// @f4 0x1419bf590  Havok/common/base/memory/router/hkMemoryRouter.h:304
namespace ns_hkAlignedAllocate_hkBlockStreamBase_Block {
extern uint32_t hkMemoryRouter_s_memoryRouter;
void hkMemoryRouter_alignedAlloc(void* base, uint32_t offset, uint32_t value);

void hkAlignedAllocate_hkBlockStreamBase_Block(uint32_t alignment, uint32_t numberOfObjects)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    uint32_t offset = numberOfObjects << 12;
    hkMemoryRouter_alignedAlloc(*(void**)((char*)tls + 0x58), offset, alignment);
}
}   // namespace ns_hkAlignedAllocate_hkBlockStreamBase_Block

// @f4 0x1419bf5d0  Havok/common/base/memory/router/hkMemoryRouter.h:312
namespace ns_hkAlignedDeallocate_hkBlockStreamBase_Block {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkAlignedDeallocate_hkBlockStreamBase_Block(uint64_t ptr)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(ptr));
  return;
}
}   // namespace ns_hkAlignedDeallocate_hkBlockStreamBase_Block

// @f4 0x1419bf670  Havok/common/base/container/blockstream/allocator/hkBlockStreamAllocator.h:18
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkBlockStreamAllocator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x1419bf6c0  Havok/common/base/container/blockstream/allocator/fixed/hkFixedBlockStreamAllocator.h:21
namespace ns_hkFixedBlockStreamAllocator_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkFixedBlockStreamAllocator_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkFixedBlockStreamAllocator_operator_delete

// @f4 0x1419bf710
namespace ns_hkBlockStreamAllocator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x10 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkBlockStreamAllocator_scalar_deleting_dtor

// @f4 0x1419bf770
namespace ns_hkFixedBlockStreamAllocator_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkFixedBlockStreamAllocator_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkFixedBlockStreamAllocator_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x70 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkFixedBlockStreamAllocator_scalar_deleting_dtor

// @f4 0x1419bf7d0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkBlockStreamBase_Block_setSize {
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1419bf7d0
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_setSize

// @f4 0x1419bf860  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct LocalAlloc {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1419bf860
template <>
void hkArray<Elem, LocalAlloc>::setSize(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_setSize
