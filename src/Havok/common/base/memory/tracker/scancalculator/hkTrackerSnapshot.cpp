// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>
#include <atomic>
#include <new>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "havok_base.h"
#include "fields/hkTrackerSnapshot.h"

// @f4 0x141abba10  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot.cpp:241
typedef unsigned __int64 hk_size_t;




struct hkMemorySnapshot
{
	struct Allocation
	{
		const void* m_start;
		int m_size;
		int m_sourceId;
		int m_status;
	};
	hkMemoryAllocator* m_mem;
	hkArrayBase<Allocation> m_allocations;
	char m_pad[0x60 - 0x18];
};

struct hkDefaultMemoryTracker
{
	struct ClassAlloc
	{
		enum { FLAG_REFERENCED_OBJECT = 1, FLAG_EXTERNAL = 2 };
		const char* m_typeName;
		hk_size_t m_size;
		void* m_ptr;
		int m_flags;
	};
};

class hkTrackerSnapshot
{
public:
	hkResult checkConsistent() const;

	hkMemoryAllocator* m_mem;
	hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocations;
	hkMemorySnapshot m_rawSnapshot;
	hkArrayBase<char> m_memSysStatistics;
};

// src: PC_PDB_2019 0x141abba10
hkResult hkTrackerSnapshot::checkConsistent() const
{
	const hkArrayBase<hkMemorySnapshot::Allocation>& allocs = m_rawSnapshot.m_allocations;

	for (int i = 0; i < allocs.getSize() - 1; i++)
	{
		if (allocs[i].m_start > allocs[i + 1].m_start)
		{
			return HK_FAILURE;
		}
	}

	const int numClassAllocs = m_classAllocations.getSize();
	for (int i = 0; i < numClassAllocs; i++)
	{
		const hkDefaultMemoryTracker::ClassAlloc& classAlloc = m_classAllocations[i];
		if (classAlloc.m_flags & hkDefaultMemoryTracker::ClassAlloc::FLAG_EXTERNAL)
		{
			continue;
		}

		int j = 0;
		for (; j < allocs.getSize(); j++)
		{
			const hkMemorySnapshot::Allocation& alloc = allocs[j];
			const char* start = (const char*)alloc.m_start;
			const char* end = start + alloc.m_size;
			const char* ptr = (const char*)classAlloc.m_ptr;
			if (ptr < start)
			{
				return HK_FAILURE;
			}
			if (ptr < end)
			{
				if (ptr + classAlloc.m_size > end)
				{
					return HK_FAILURE;
				}
				break;
			}
		}
		if (j >= allocs.getSize())
		{
			return HK_FAILURE;
		}
	}
	return HK_SUCCESS;
}

// @f4 0x141abbb80  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot.cpp:344
namespace ns_hkTrackerSnapshot_findAllocationForClassAllocation {
// src: PC_PDB_2019 0x141abbb80

namespace hkMemorySnapshot {
struct Allocation {
    const void* m_start;
    int m_size;
    int m_sourceId;
    int m_traceId;
    signed char m_status;
};
}

namespace hkDefaultMemoryTracker {
struct ClassAlloc {
    const char* m_typeName;
    unsigned __int64 m_size;
    void* m_ptr;
    int m_flags;
};
}

struct hkTrackerSnapshot {
    char m_pad00[0x20];
    hkMemorySnapshot::Allocation* m_allocations;
    int m_numAllocations;
    char m_pad2c[0x68];

    hkMemorySnapshot::Allocation const* findAllocationForClassAllocation(
        hkDefaultMemoryTracker::ClassAlloc const& classAlloc);
};

// src: PC_PDB_2019 0x141abbb80
hkMemorySnapshot::Allocation const* hkTrackerSnapshot::findAllocationForClassAllocation(
    hkDefaultMemoryTracker::ClassAlloc const& classAlloc)
{
    hkMemorySnapshot::Allocation* base = m_allocations;
    int num = m_numAllocations;

    for (;;) {
        if (num <= 0) return 0;
        const char* ws = (const char*)classAlloc.m_ptr;
        const char* we = ws + classAlloc.m_size;
        int half = num / 2;
        hkMemorySnapshot::Allocation* a = base + half;
        const char* as = (const char*)a->m_start;

        if (we < as) {
            num = half;
        } else if (ws >= as + a->m_size) {
            num = num + (-1 - half);
            base = base + (half + 1);
        } else {
            if (ws < as || we > as + a->m_size) return 0;
            return a;
        }
    }
}
}   // namespace ns_hkTrackerSnapshot_findAllocationForClassAllocation

// @f4 0x141abbc70  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot.cpp:42
namespace ns_hkTrackerSnapshot_ctor {
extern uint8_t s_malloc[];
extern void hkMemorySnapshot_ctor(uint64_t, uint64_t);

uint64_t * hkTrackerSnapshot_ctor(uint64_t *self)
{
  *self = reinterpret_cast<uint64_t>(s_malloc);
  self[1] = 0;
  *(uint32_t *)(self + 2) = 0;
  *(uint32_t *)&((fields::hkTrackerSnapshot *)self)->m_classAllocations_m_capacityAndFlags = 0x80000000;
  hkMemorySnapshot_ctor((uint64_t)(self + 3), (uint64_t)(0));
  self[0xf] = 0;
  *(uint32_t *)(self + 0x10) = 0;
  *(uint32_t *)&((fields::hkTrackerSnapshot *)self)->m_memSysStatistics_m_capacityAndFlags = 0x80000000;
  return self;
}
}   // namespace ns_hkTrackerSnapshot_ctor

// @f4 0x141abbcd0  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot.cpp:47
namespace ns_hkTrackerSnapshot_ctor_hkMemoryAllocator {
// src: PC_PDB_2019 0x141abbcd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)


struct hkArrayBase_hkDefaultMemoryTracker_ClassAlloc
{
    hkArrayBase_hkDefaultMemoryTracker_ClassAlloc() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkMemorySnapshot
{
public:
    hkMemorySnapshot(hkMemoryAllocator*);
    ~hkMemorySnapshot();

    uint8_t data[0x60];
};

struct hkArrayBase_char
{
    hkArrayBase_char() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkTrackerSnapshot
{
public:
    hkTrackerSnapshot(hkMemoryAllocator*);

    hkMemoryAllocator* m_mem;   // 00
    hkArrayBase_hkDefaultMemoryTracker_ClassAlloc m_classAllocations;   // 08 hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>
    hkMemorySnapshot m_rawSnapshot;   // 18
    hkArrayBase_char m_memSysStatistics;   // 78 hkArrayBase<char>
};

hkTrackerSnapshot::hkTrackerSnapshot(hkMemoryAllocator* mem)
    : m_mem(mem), m_classAllocations(), m_rawSnapshot(0), m_memSysStatistics()
{
}
}   // namespace ns_hkTrackerSnapshot_ctor_hkMemoryAllocator

// @f4 0x141abbd30  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot.cpp:53
namespace ns_hkTrackerSnapshot_ctor_2 {

namespace hkDefaultMemoryTracker {
struct ClassAlloc {
    uint64_t m_data;
};
}

template <class T>
struct hkArrayBase {
    hkArrayBase() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    void _append(hkMemoryAllocator& alloc, const T* items, int count);

    T* m_data;
    int m_size;
    int m_capacity;
};

class hkMemorySnapshot {
public:
    hkMemorySnapshot(const hkMemorySnapshot& rhs);
    char m_storage[96];
};

class hkTrackerSnapshot {
public:
    hkMemoryAllocator* m_mem;
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocations;
    hkMemorySnapshot m_rawSnapshot;
    hkArrayBase<char> m_memSysStatistics;

    hkTrackerSnapshot(const hkTrackerSnapshot& rhs);
};

// src: PC_PDB_2019 0x141abbd30
hkTrackerSnapshot::hkTrackerSnapshot(const hkTrackerSnapshot& rhs)
    : m_mem(rhs.m_mem)
    , m_classAllocations()
    , m_rawSnapshot(rhs.m_rawSnapshot)
    , m_memSysStatistics()
{
    m_classAllocations._append(*m_mem, rhs.m_classAllocations.m_data, rhs.m_classAllocations.m_size);
}
}   // namespace ns_hkTrackerSnapshot_ctor_2

// @f4 0x141abbdc0  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot.cpp:58
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

void hkMemorySnapshot_dtor(void* nested);

struct Nested {
    uint8_t unk00[0x60];
};

struct DualBuffer {
    Allocator* allocator;
    void* data1;
    uint32_t unk10;
    int32_t count1;
    Nested nested;
    void* data2;
    uint32_t unk80;
    int32_t count2;
};

void hkTrackerSnapshot_dtor(DualBuffer* object)
{
    Allocator* allocator = object->allocator;
    int32_t count1 = object->count1;
    object->unk10 = 0;
    if (count1 >= 0)
    {
        uint32_t bytes1 = static_cast<uint32_t>(count1 & 0x3fffffff) * 32;
        allocator->unk20(object->data1, bytes1);
    }
    object->data1 = 0;
    (&object->count1)[0] = static_cast<int32_t>(0x80000000u);
    int32_t count2 = object->count2;
    allocator = object->allocator;
    object->unk80 = 0;
    if (count2 >= 0)
    {
        uint32_t bytes2 = static_cast<uint32_t>(count2 & 0x3fffffff);
        allocator->unk20(object->data2, bytes2);
    }
    object->data2 = 0;
    object->count2 = static_cast<int32_t>(0x80000000u);
    hkMemorySnapshot_dtor(&object->nested);
}

// @f4 0x141abbe50  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot.cpp:26
struct Record { unsigned char unknown[16]; uint64_t key; };

int compareClassAllocs(const Record* left, const Record* right)
{
    return left->key < right->key;
}

// @f4 0x141abbe70  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot.cpp:32
struct SwapItem
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

void arrayBaseSwap_hkDefaultMemoryTracker_ClassAlloc(SwapItem* a, SwapItem* b)
{
    void* aPtr = a->unk00;
    uint32_t aField8 = a->unk08;
    uint32_t aFieldC = a->unk0c;

    uint32_t bFieldC = b->unk0c;
    uint32_t bField8 = b->unk08;
    void* bPtr = b->unk00;

    a->unk00 = bPtr;
    a->unk08 = bField8;
    a->unk0c = bFieldC;

    b->unk00 = aPtr;
    b->unk08 = aField8;
    b->unk0c = aFieldC;
}

// @f4 0x141abbf50  Havok/common/base/algorithm/sort/hkSort.inl:92
namespace ns_hkAlgorithm_quickSortRecursive_hkDefaultMemoryTracker {
// src: PC_PDB_2019 0x141abbf50





class hkDefaultMemoryTracker { public: struct ClassAlloc { const char* m_typeName; uint64_t m_size; void* m_ptr; int m_flags; }; };

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef unsigned int (*CmpFn_t)(const hkDefaultMemoryTracker::ClassAlloc&, const hkDefaultMemoryTracker::ClassAlloc&);
template <>
void hkAlgorithm::quickSortRecursive<hkDefaultMemoryTracker::ClassAlloc, CmpFn_t>(hkDefaultMemoryTracker::ClassAlloc* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkDefaultMemoryTracker::ClassAlloc str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkDefaultMemoryTracker::ClassAlloc* pi = pArr + i;
                hkDefaultMemoryTracker::ClassAlloc* pj = pArr + j;
                __declspec(align(16)) hkDefaultMemoryTracker::ClassAlloc zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkDefaultMemoryTracker

// @f4 0x141abc210  Havok/common/base/container/array/hkarray.inl:406
namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_append {
// hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_append  // src: PC_PDB_2019 0x141abc210
// The element type and the array header as the game lays them out.  // src: PDB 1.10.155
struct ClassAlloc
{
	const char* m_typeName;
	unsigned __int64 m_size;
	void* m_ptr;
	int m_flags;
};

struct hkArrayBaseClassAlloc
{
	ClassAlloc* m_data;
	int m_size;
	int m_capacityAndFlags;

	void hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_append(void* alloc, const ClassAlloc* a, int numtoinsert);
};

typedef int hkResult;

// hkArrayUtil::_reserve  // src: PDB 1.10.155
extern "C" void hkArrayUtil_reserve(hkResult* result, void* alloc, void** data, int capacity, int itemSize);

void hkArrayBaseClassAlloc::hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_append(void* alloc, const ClassAlloc* a, int numtoinsert)
{
	const int newSize = m_size + numtoinsert;
	const int capacity = m_capacityAndFlags & 0x3FFFFFFF;
	if (newSize > capacity)
	{
		std::atomic_signal_fence(std::memory_order_seq_cst);
		if (capacity < newSize)
		{
			int newCapacity = newSize;
			const int doubled = capacity * 2;
			if (newSize < doubled)
				newCapacity = doubled;
			hkResult result;
			hkArrayUtil_reserve(&result, alloc, (void**)&m_data, newCapacity, 32);
		}
	}
	ClassAlloc* dest = m_data + m_size;
	const __int64 count = numtoinsert;
	std::atomic_signal_fence(std::memory_order_seq_cst);
	for (__int64 i = 0; i < count; ++i)
	{
		ClassAlloc* current = dest + i;
		if (current)
			*current = a[i];
	}
	m_size = newSize;
}
}   // namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_append

// @f4 0x141abc2d0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141abc2d0)


struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_clearAndDeallocate

// @f4 0x141abc330  Havok/common/base/container/array/hkarray.inl:361
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray* array, uint32_t itemSize);

Entry* hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_expandOne(EntryArray* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x20);

    return array->data + array->size++;
}

// @f4 0x141abc380  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_reserve {
struct HashSlot;
struct HashTable;

struct LocalHashSlot
{
    uint32_t value;
};

struct LocalHashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

LocalHashSlot* hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_reserve(LocalHashTable* table, LocalHashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, alloc, (HashTable*)table, n, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_reserve

// @f4 0x141abc3e0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_setSize {
struct Elem {
    uint8_t unk00[32];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141abc3e0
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
}   // namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_setSize

// @f4 0x142aeaed0  Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot.cpp:23
void atexit_s_malloc();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_s_malloc()
{
    atexit_atonexit(atexit_s_malloc);
}

// @f4 0x142bfcb30
namespace ns_atexit_s_malloc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char s_malloc;
void hkMemoryAllocator_dtor(void *object);

void atexit_s_malloc() { hkMemoryAllocator_dtor(&s_malloc); }
}   // namespace ns_atexit_s_malloc
