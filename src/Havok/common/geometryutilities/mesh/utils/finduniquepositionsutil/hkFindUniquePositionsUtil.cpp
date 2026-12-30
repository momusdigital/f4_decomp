// Functions of Havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkFindUniquePositionsUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141ffc450  Havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkFindUniquePositionsUtil.cpp:15
namespace ns_hkFindUniquePositionsUtil_reset {
// src: PC_PDB_2019 0x141ffc450
// Empties the position, hash-map and entry stores and reserves room for sizeEstimate of each.


struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: Havok (hkMemoryAllocator)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkContainerHeapAllocator)
struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);
};

// src: Havok (hkArray)
template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff
    };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }
    void clear() { m_size = 0; }

    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(Allocator().get(this), this, newSize, sizeof(T));
        }
        return HK_SUCCESS;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};




// src: Havok (hkPointerMap)
template <class K, class V, class Allocator>
class hkPointerMap
{
public:
    void clear() { m_map.clear(); }
    void reserve(int numElements) { m_map.reserve(numElements); }

    hkMap<unsigned __int64, unsigned __int64, Allocator> m_map;
};

struct hkVector4f
{
    float x, y, z, w;
};

// src: PC_PDB_2019 (hkFindUniquePositionsUtil)
class hkFindUniquePositionsUtil
{
public:
    struct Entry
    {
        int m_positionIndex;
        int m_nextEntryIndex;
    };

    void reset(int sizeEstimate);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_positions;                    // 00
    hkPointerMap<unsigned int, int, hkContainerHeapAllocator> m_hashMap;          // 10
    hkArray<Entry, hkContainerHeapAllocator> m_entries;                           // 20
};

void hkFindUniquePositionsUtil::reset(int sizeEstimate)
{
    m_positions.clear();
    m_positions.reserve(sizeEstimate);
    m_hashMap.clear();
    m_hashMap.reserve(sizeEstimate);
    m_entries.clear();
    m_entries.reserve(sizeEstimate);
}
}   // namespace ns_hkFindUniquePositionsUtil_reset

// @f4 0x141ffc510  Havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkFindUniquePositionsUtil.cpp:37
namespace ns_hkFindUniquePositionsUtil_addPosition {
class hkFindUniquePositionsUtil
{
public:
    int addPosition(const hkVector4f& position);

private:
    struct Entry {
        int m_positionIndex;
        int m_next;
    };

    hkArray<hkVector4f> m_positions;
    hkPointerMap<hkUint32, int> m_hashToEntry;
    hkArray<Entry> m_entries;
};

// src: PC_PDB_2019 0x141ffc510
int hkFindUniquePositionsUtil::addPosition(const hkVector4f& pos)
{
    const __m128i bits = _mm_castps_si128(pos.m_quad);
    const hkUint32 y = _mm_cvtsi128_si32(_mm_shuffle_epi32(bits, 0x55));
    const hkUint32 z = _mm_cvtsi128_si32(_mm_shuffle_epi32(bits, 0xaa));
    const hkUint32 x = _mm_cvtsi128_si32(bits);
    const hkUint32 hash = (((y << 16) | (y >> 16)) ^ _rotr(z, 3) ^ x) & ~1u;
    const hkPointerMap<hkUint32, int>::Iterator key = m_hashToEntry.findKey(hash);
    const int positionIndex = m_positions.getSize();

    if (!m_hashToEntry.isValid(key)) {
        m_positions.pushBack(pos);
        const int entryIndex = m_entries.getSize();
        Entry& appended = m_entries.expandOne();
        appended.m_positionIndex = positionIndex;
        appended.m_next = -1;
        m_hashToEntry.insert(hash, entryIndex);
    } else {
        const int headIndex = m_hashToEntry.getValue(key);
        const Entry* entry = &m_entries[headIndex];
        do {
            if (m_positions[entry->m_positionIndex].allExactlyEqual<3>(pos))
                return entry->m_positionIndex;
            if (entry->m_next < 0) {
                m_positions.pushBack(pos);
                const int entryIndex = m_entries.getSize();
                Entry& appended = m_entries.expandOne();
                Entry& head = m_entries[headIndex];
                appended.m_positionIndex = positionIndex;
                appended.m_next = head.m_next;
                head.m_next = entryIndex;
                break;
            }
            entry = &m_entries[entry->m_next];
        } while (true);
    }
    return positionIndex;
}
}   // namespace ns_hkFindUniquePositionsUtil_addPosition

// @f4 0x141ffc720  Havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkFindUniquePositionsUtil.cpp:96
extern void hkFindUniquePositionsUtil_addPosition(uint64_t, uint64_t);

void hkFindUniquePositionsUtil_addPositions(uint64_t self,int64_t pos,int numPos)
{
  int64_t value1;

  value1 = (int64_t)numPos * 0x10 + pos;
  for (; pos != value1; pos = pos + 0x10) {
    hkFindUniquePositionsUtil_addPosition((uint64_t)(self), (uint64_t)(pos));
  }
  return;
}

// @f4 0x141ffc770  Havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkFindUniquePositionsUtil.cpp:105
namespace ns_hkFindUniquePositionsUtil_findPosition {
class Dummy;


template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };

    Dummy* findKey(K key) const;

    Pair* m_elem;       // 0x00
    int m_numElems;     // 0x08
    int m_hashMod;      // 0x0c
};


template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};


template <class K, class V, class A>
class hkPointerMap : public hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >
{
};

class hkFindUniquePositionsUtil
{
public:
    struct Entry
    {
        int m_positionIndex;    // 0x00
        int m_next;             // 0x04
    };

    int findPosition(const hkVector4f& pos) const;

    hkArray<hkVector4f> m_positions;                                    // 0x00
    hkPointerMap<unsigned int, int, hkContainerHeapAllocator> m_hashMap;  // 0x10
    hkArray<Entry> m_entries;                                           // 0x20
};

// src: PC_PDB_2019 0x141ffc770
int hkFindUniquePositionsUtil::findPosition(const hkVector4f& pos) const
{
    const __m128i bits = _mm_castps_si128(pos.m_quad);
    const unsigned int x = (unsigned int)_mm_cvtsi128_si32(bits);
    const unsigned int y = (unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(bits, 0x55));
    const unsigned int z = (unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(bits, 0xaa));
    const unsigned __int64 hash = (((unsigned __int64)((z >> 3) | (z << 29)) ^ (unsigned __int64)((y << 16) | (y >> 16))) ^ x) & 0xfffffffeull;

    const int index = (int)(size_t)m_hashMap.findKey(hash);
    if (index <= m_hashMap.m_hashMod)
    {
        const Entry* entry = &m_entries.m_data[(int)m_hashMap.m_elem[index].value];
        for (;;)
        {
            const __m128 eq = _mm_cmpeq_ps(m_positions.m_data[entry->m_positionIndex].m_quad, pos.m_quad);
            if ((_mm_movemask_ps(eq) & 7) == 7)
                return entry->m_positionIndex;
            if (entry->m_next < 0)
                break;
            entry = &m_entries.m_data[entry->m_next];
        }
    }
    return -1;
}
}   // namespace ns_hkFindUniquePositionsUtil_findPosition

// @f4 0x141ffc860  Havok/common/geometryutilities/mesh/utils/finduniquepositionsutil/hkFindUniquePositionsUtil.cpp:136
uint32_t hkMapBase_getSizeInBytesFor();

size_t hkFindUniquePositionsUtil_getSizeInBytesFor(int count)
{
    size_t index = (size_t)(int64_t)count;
    uint32_t base = hkMapBase_getSizeInBytesFor();
    size_t alignedIndex = (index * 8 + 0xf) & 0xfffffffffffffff0;
    size_t alignedBase = (base + 0xf) & 0xfffffffffffffff0;
    return alignedBase + alignedIndex + index * 16;
}

// @f4 0x141ffc990  Havok/common/base/container/pointermap/hkpointermap.h:120
void hkMapBase_ctor_uint64(void*);

void* hkPointerMap_unsigned_int_int_hkContainerHeapAllocator_ctor(void* apArg1)
{
    hkMapBase_ctor_uint64(apArg1);
    return apArg1;
}

// @f4 0x141ffc9e0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkFindUniquePositionsUtil_Entry_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkFindUniquePositionsUtil
{
	struct Entry
	{
		char m_pad[8];
	};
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

// src: PC_PDB_2019 0x141ffc9e0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkFindUniquePositionsUtil::Entry>;
}   // namespace ns_hkArrayBase_hkFindUniquePositionsUtil_Entry_expandOne

// @f4 0x141ffca30  Havok/common/base/container/array/hkarray.inl:76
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

LocalHashSlot* hkArrayBase_hkFindUniquePositionsUtil_Entry_reserve(LocalHashTable* table, LocalHashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141ffcab0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_expandOne_hkFindUniquePositionsUtil {
struct QwordArray;

struct LocalQwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

uint64_t* hkArray_expandOne_hkFindUniquePositionsUtil(LocalQwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_expandOne_hkFindUniquePositionsUtil

// @f4 0x141ffcba0  Havok/common/base/container/array/hkarray.h:346
namespace ns_hkArray_hkFindUniquePositionsUtil_Entry_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141ffcba0
template <>
hkResult hkArray<Elem, LocalAlloc>::reserve(int size) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < size) {
        int cap2 = 2 * cap;
        int newCap = (size < cap2) ? cap2 : size;
        return hkArrayUtil::_reserve(LocalAlloc::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkFindUniquePositionsUtil_Entry_hkContainerHeapAllocator_reserve
