// Functions of Havok/common/base/container/pointermultimap/hkMultiMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkMultiMap.h"

// @f4 0x1419ea200  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:52
namespace ns_hkMultiMap_ctor_hkMultiMapOperations_int {
// src: PC_PDB_2019 0x1419ea200
// hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>,
//           hkContainerHeapAllocator>::hkMultiMap
// Sizes the map's pair table for the requested element count and starts it empty.

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
};

// The heap allocator the engine's containers take their blocks from.
struct hkContainerHeapAllocator
{
	class Allocator : public hkMemoryAllocator
	{
	public:
		virtual void* blockAlloc(int numBytes);
		virtual void blockFree(void* p, int numBytes);
	};
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;


template <typename KEY, typename VAL, typename OPS, typename ALLOC>
class hkMultiMap
{
public:
	struct Pair
	{
		KEY key;     // 0x0
		VAL value;   // 0x8
	};

	hkMultiMap(int numElements);

	Pair* m_elem;     // 0x0
	int m_numElems;   // 0x8
	int m_hashMod;    // 0xc
};

// The map's own clear(), out of line.
void hkMultiMap_clear_hkMultiMapOperations(hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>* self);

template <typename KEY, typename VAL, typename OPS, typename ALLOC>
hkMultiMap<KEY, VAL, OPS, ALLOC>::hkMultiMap(int numElements)
{
	m_numElems = 0;
	int hashMod = 4;
	if (numElements * 3 > hashMod)
	{
		do
		{
			hashMod *= 2;
		} while (hashMod < numElements * 3);
	}
	hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
	m_elem = static_cast<Pair*>(allocator.blockAlloc(hashMod * (int)sizeof(Pair)));
	m_hashMod = hashMod - 1;
	hkMultiMap_clear_hkMultiMapOperations(this);
}

template class hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>;
}   // namespace ns_hkMultiMap_ctor_hkMultiMapOperations_int

// @f4 0x1419ea2b0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:33
namespace ns_hkMultiMap_ctor_uint64_hkMultiMapOperations {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t hkContainerHeapAllocator_s_alloc;
extern void hkMultiMap_clear_hkMultiMapOperations(uint64_t);

int64_t * hkMultiMap_ctor_uint64_hkMultiMapOperations(int64_t *self)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(hkContainerHeapAllocator_s_alloc + 8)))((uint64_t)(&hkContainerHeapAllocator_s_alloc), (uint64_t)(0x100));
  *(uint32_t *)(self + 1) = 0;
  *(uint32_t *)((int64_t)self + 0xc) = 0xf;
  *self = value1;
  if (value1 != 0) {
    hkMultiMap_clear_hkMultiMapOperations((uint64_t)(self));
  }
  return self;
}
}   // namespace ns_hkMultiMap_ctor_uint64_hkMultiMapOperations

// @f4 0x1419ea300  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:52
namespace ns_hkMultiMap_ctor_hkMultiMapIntegralOperations_int {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename K, typename V, typename OPS, typename Allocator>
class hkMultiMap {
public:
    enum { s_minimumCapacity = 4 };
    struct Pair { K key; V value; };
    hkMultiMap(int nelem);
    void hkMultiMap_clear_hkMultiMapIntegralOperations();   // clear()
    Pair* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0c
};

// src: PC_PDB_2019 0x1419ea300
template <>
hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::hkMultiMap(int nelem) {
    int sizeNeeded = nelem * 3;
    m_numElems = 0;
    int cap = s_minimumCapacity;
    while (cap < sizeNeeded)
        cap *= 2;
    m_elem = static_cast<Pair*>(hkContainerHeapAllocator::get().blockAlloc(cap * sizeof(Pair)));
    m_hashMod = cap - 1;
    hkMultiMap_clear_hkMultiMapIntegralOperations();
}
}   // namespace ns_hkMultiMap_ctor_hkMultiMapIntegralOperations_int

// @f4 0x1419ea3b0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:33
namespace ns_hkMultiMap_ctor_uint64_hkMultiMapIntegralOperations {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t hkContainerHeapAllocator_s_alloc;
extern void hkMultiMap_clear_hkMultiMapIntegralOperations(uint64_t);

int64_t * hkMultiMap_ctor_hkMultiMapIntegralOperations(int64_t *self)
{
  int64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(hkContainerHeapAllocator_s_alloc + 8)))((uint64_t)(&hkContainerHeapAllocator_s_alloc), (uint64_t)(0x100));
  *(uint32_t *)(self + 1) = 0;
  *(uint32_t *)((int64_t)self + 0xc) = 0xf;
  *self = value1;
  if (value1 != 0) {
    hkMultiMap_clear_hkMultiMapIntegralOperations((uint64_t)(self));
  }
  return self;
}
}   // namespace ns_hkMultiMap_ctor_uint64_hkMultiMapIntegralOperations

// @f4 0x1419ea400  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:174
namespace ns_hkMultiMap_dtor_hkMultiMapOperations {
// addr: 0x1419ea430
// src: reasoned from allocator vtable layout and array record fields

struct hkMemoryAllocator {
    virtual void dtor();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void blockFree(void* block, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Array {
    void* data;
    uint32_t flags;
    uint32_t count;
};

void hkMultiMap_dtor_hkMultiMapOperations(Array* self)
{
    if ((self->flags & 0x80000000u) != 0)
        return;
    hkMemoryAllocator* alloc = &hkContainerHeapAllocator_s_alloc;
    alloc->blockFree(self->data, (self->count + 1) * 16);
}
}   // namespace ns_hkMultiMap_dtor_hkMultiMapOperations

// @f4 0x1419ea430  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:174
namespace ns_hkMultiMap_dtor_hkMultiMapIntegralOperations {
// addr: 0x1419ea430
// src: reasoned from allocator vtable layout and array record fields

struct hkMemoryAllocator {
    virtual void dtor();
    virtual void* blockAlloc(int32_t numBytes);
    virtual void blockFree(void* block, int32_t numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Array {
    void* data;
    uint32_t flags;
    uint32_t count;
};

void hkMultiMap_dtor_hkMultiMapIntegralOperations(Array* self)
{
    if ((self->flags & 0x80000000u) != 0)
        return;
    hkMemoryAllocator* alloc = &hkContainerHeapAllocator_s_alloc;
    alloc->blockFree(self->data, (self->count + 1) * 16);
}
}   // namespace ns_hkMultiMap_dtor_hkMultiMapIntegralOperations

// @f4 0x1419ea460  Havok/common/base/container/pointermultimap/hkMultiMap.h:46
namespace ns_hkMultiMap_operator_new_hkMultiMapOperations {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMultiMap_operator_new_hkMultiMapOperations()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMultiMap_operator_new_hkMultiMapOperations

// @f4 0x1419ea4a0  Havok/common/base/container/pointermultimap/hkMultiMap.h:46
namespace ns_hkMultiMap_operator_new_hkMultiMapIntegralOperations {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMultiMap_operator_new_hkMultiMapIntegralOperations()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMultiMap_operator_new_hkMultiMapIntegralOperations

// @f4 0x1419ea4f0  Havok/common/base/container/pointermultimap/hkMultiMap.h:46
namespace ns_hkMultiMap_operator_delete_hkMultiMapOperations {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMultiMap_operator_delete_hkMultiMapOperations(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMultiMap_operator_delete_hkMultiMapOperations

// @f4 0x1419ea540  Havok/common/base/container/pointermultimap/hkMultiMap.h:46
namespace ns_hkMultiMap_operator_delete_hkMultiMapIntegralOperations {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hkMultiMap_operator_delete_hkMultiMapIntegralOperations(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMultiMap_operator_delete_hkMultiMapIntegralOperations

// @f4 0x1419ea5c0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:149
void hkMultiMap_clear_hkMultiMapOperations(int64_t *self)
{
  int value1;
  int64_t index;
  int64_t value3;

  value1 = *(int *)((int64_t)self + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    index = 0;
    do {
      *(uint64_t *)(index + *self) = 0xffffffffffffffff;
      value3 = value3 + -1;
      index = index + 0x10;
    } while (value3 != 0);
  }
  *(uint32_t *)(self + 1) = *(uint32_t *)(self + 1) & 0x80000000;
  return;
}

// @f4 0x1419ea5f0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:149
void hkMultiMap_clear_hkMultiMapIntegralOperations(int64_t *self)
{
  int value1;
  int64_t index;
  int64_t value3;

  value1 = *(int *)((int64_t)self + 0xc) + 1;
  value3 = (int64_t)value1;
  if (0 < value1) {
    index = 0;
    do {
      *(uint64_t *)(index + *self) = 0xffffffffffffffff;
      value3 = value3 + -1;
      index = index + 0x10;
    } while (value3 != 0);
  }
  *(uint32_t *)(self + 1) = *(uint32_t *)(self + 1) & 0x80000000;
  return;
}

// @f4 0x1419ea620  Havok/common/base/container/pointermultimap/hkMultiMap.h:33
namespace ns_hkMultiMapIntegralOperations_equal {
// src: PC_PDB_2019 0x1419ea620
//
// hkMultiMapIntegralOperations::equal: the hash table compares two of its
// integral keys and reports the result as a number, so one is equal and zero is
// not.

struct hkMultiMapIntegralOperations
{
	static unsigned int equal(unsigned __int64 key0, unsigned __int64 key1);
};

unsigned int hkMultiMapIntegralOperations::equal(unsigned __int64 key0, unsigned __int64 key1)
{
	return key0 == key1;
}
}   // namespace ns_hkMultiMapIntegralOperations_equal

// @f4 0x1419ea630  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:246
namespace ns_hkMultiMap_findKey_hkMultiMapOperations {
// Dummy* hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::findKey(unsigned __int64 key) const
// src: PC_PDB_2019 0x1419ea630
struct Dummy;

struct Pair
{
    unsigned __int64 key;
    unsigned __int64 val;
};

struct Map
{
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    static unsigned int hash(unsigned __int64 key, unsigned int mod) { return (unsigned int)(key >> 4) * 2654435761U & mod; }
    static bool isValid(unsigned __int64 key) { return key != (unsigned __int64)-1; }
    Dummy* hkMultiMap_findKey_hkMultiMapOperations(unsigned __int64 key) const;
};

Dummy* Map::hkMultiMap_findKey_hkMultiMapOperations(unsigned __int64 key) const
{
    for (unsigned int i = hash(key, m_hashMod); isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
    {
        if (m_elem[i].key == key)
            return (Dummy*)(unsigned __int64)i;
    }
    return (Dummy*)(__int64)(m_hashMod + 1);
}
}   // namespace ns_hkMultiMap_findKey_hkMultiMapOperations

// @f4 0x1419ea680  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:246
uint64_t hkMultiMap_findKey_hkMultiMapIntegralOperations(int64_t *self,int64_t key)
{
  uint32_t value1;
  int64_t value2;
  uint32_t value3;

  value1 = *(uint32_t *)((int64_t)self + 0xc);
  value3 = (int)key * -0x61c8864f & value1;
  value2 = *(int64_t *)(*self + (uint64_t)value3 * 0x10);
  while( true ) {
    if (value2 == -1) {
      return (int64_t)(int)(value1 + 1);
    }
    if (value2 == key) break;
    value3 = value3 + 1 & value1;
    value2 = *(int64_t *)(*self + (uint64_t)value3 * 0x10);
  }
  return (uint64_t)value3;
}

// @f4 0x1419ea6d0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:261
namespace ns_hkMultiMap_findKeyWithValue_hkMultiMapOperations {
// src: PC_PDB_2019 0x1419ea6d0
struct Dummy { };

struct MultiMap {
    void *entries;
    unsigned int field8;
    int mask;
};

// public: class Dummy * __ptr64 __cdecl hkMultiMap<unsigned __int64,unsigned __int64,struct hkMultiMapOperations<unsigned __int64>,struct hkContainerHeapAllocator>::findKeyWithValue(unsigned __int64,unsigned __int64)const __ptr64
// src: PC_PDB_2019 0x1419ea6d0
Dummy *findKeyWithValue(const MultiMap *self, unsigned __int64 key, unsigned __int64 val)
{
    unsigned int idx = (unsigned int)(key >> 4) * 0x9e3779b1u;
    idx &= self->mask;
    for (;;) {
        unsigned __int64 *e = (unsigned __int64 *)self->entries + (unsigned __int64)idx * 2;
        if (*e++ == (unsigned __int64)-1) {
            int n = self->mask + 1;
            return (Dummy *)(__int64)n;
        }
        if (e[-1] == key && e[0] == val)
            return (Dummy *)(unsigned __int64)idx;
        idx = (idx + 1) & self->mask;
    }
}
}   // namespace ns_hkMultiMap_findKeyWithValue_hkMultiMapOperations

// @f4 0x1419ea720  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:261
namespace ns_hkMultiMap_findKeyWithValue_hkMultiMapIntegralOperations {
// src: PC_PDB_2019 0x1419ea720
// Havok open-addressed multi-map: a hash probe for the pair (key, value).
// Entries are 16-byte key/value pairs; an empty slot is marked by a key of ~0.

class Dummy;


struct hkMultiMapIntegralOperations
{
	static unsigned int hash(unsigned __int64 key) { return (unsigned int)key * 0x9e3779b1u; }
	static bool isValid(unsigned __int64 key) { return key != (unsigned __int64)-1; }
};

template <typename KEY, typename VAL, typename OPS, typename ALLOC>
class hkMultiMap
{
public:
	struct Pair
	{
		KEY m_key;
		VAL m_val;
	};

	Pair* m_elem;
	int m_numElems;
	int m_hashMod;

	static bool matches(const Pair& elem, const KEY& key, const VAL& val)
	{
		return elem.m_key == key && elem.m_val == val;
	}

	Dummy* findKeyWithValue(KEY key, VAL val) const;
};

typedef hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations,
	hkContainerHeapAllocator> hkMultiMapULL;

Dummy* hkMultiMapULL::findKeyWithValue(unsigned __int64 key, unsigned __int64 val) const
{
	unsigned int index = hkMultiMapIntegralOperations::hash(key);
	for (;;)
	{
		index &= m_hashMod;
		if (!hkMultiMapIntegralOperations::isValid(m_elem[index].m_key))
			break;
		if (matches(m_elem[index], key, val))
			return (Dummy*)(unsigned __int64)index;
		index++;
	}
	return (Dummy*)(__int64)(m_hashMod + 1);
}
}   // namespace ns_hkMultiMap_findKeyWithValue_hkMultiMapIntegralOperations

// @f4 0x1419ea760  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:87
namespace ns_hkMultiMap_findNumEntries_hkMultiMapOperations {
struct MultiMapEntry
{
    uint64_t key;
    uint64_t value;
};

struct MultiMap
{
    MultiMapEntry* entries;
    uint8_t unknown008[0x4];
    uint32_t mask;
};

int hkMultiMap_findNumEntries(const MultiMap* object, uint64_t firstKey, uint64_t val)
{
    uint32_t mask = object->mask;
    MultiMapEntry* entries = object->entries;
    int count = 0;
    uint32_t index = ((uint32_t)(firstKey >> 4) * 0x9e3779b1u) & mask;
    while (entries[index].key != -1)
    {
        if (entries[index].key == firstKey && entries[index].value == val)
            ++count;
        index = (index + 1) & mask;
    }
    return count;
}
}   // namespace ns_hkMultiMap_findNumEntries_hkMultiMapOperations

// @f4 0x1419ea820  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:87
namespace ns_hkMultiMap_findNumEntries_hkMultiMapIntegralOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Number of entries holding both key and val.
    // src: PC_PDB_2019 0x1419ea820
    int findNumEntries(KEY key, VAL val) const
    {
        int numFound = 0;
        for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key) && m_elem[i].val == val)
            {
                numFound++;
            }
        }
        return numFound;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};



template int hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::findNumEntries(unsigned __int64 key, unsigned __int64 val) const;
}   // namespace ns_hkMultiMap_findNumEntries_hkMultiMapIntegralOperations

// @f4 0x1419ea8d0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:278
namespace ns_hkMultiMap_findOrInsertKey_hkMultiMapOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1419ea8d0
    Iterator findOrInsertKey(KEY key, VAL def)
    {
        if ((m_numElems + 1) * 2 > m_hashMod)
        {
            resizeTable(m_hashMod + m_hashMod + 2);
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};


template Dummy* hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::findOrInsertKey(unsigned __int64 key, unsigned __int64 def);
}   // namespace ns_hkMultiMap_findOrInsertKey_hkMultiMapOperations

// @f4 0x1419ea990  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:278
namespace ns_hkMultiMap_findOrInsertKey_hkMultiMapIntegralOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1419ea990
    Iterator findOrInsertKey(KEY key, VAL def)
    {
        if ((m_numElems + 1) * 2 > m_hashMod)
        {
            resizeTable(m_hashMod + m_hashMod + 2);
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); true; i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                return reinterpret_cast<Iterator>(hkUlong(i));
            }
            if (!OPS::isValid(m_elem[i].key))
            {
                break;
            }
        }

        m_elem[i].key = key;
        m_elem[i].val = def;
        m_numElems++;
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};



template Dummy* hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::findOrInsertKey(unsigned __int64 key, unsigned __int64 def);
}   // namespace ns_hkMultiMap_findOrInsertKey_hkMultiMapIntegralOperations

// @f4 0x1419eaa50  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:310
namespace ns_hkMultiMap_get_hkMultiMapOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;



class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1419eaa50
    hkResult get(KEY key, VAL* out) const
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            *out = getValue(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

struct hkContainerHeapAllocator;

template hkResult hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::get(unsigned __int64 key, unsigned __int64* out) const;
}   // namespace ns_hkMultiMap_get_hkMultiMapOperations

// @f4 0x1419eaac0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:310
namespace ns_hkMultiMap_get_hkMultiMapIntegralOperations {
struct hkMultiMapIntegralOperations {};
struct hkContainerHeapAllocator {};
class Dummy;

struct hkResult
{
    hkResult(int e) throw() : m_enum(e) {}
    ~hkResult() throw() {}
    int m_enum;
};

template <typename K, typename V, typename Ops, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        uint64_t key;
        uint64_t value;
    };

    Dummy* findKey(uint64_t key) const;
    hkResult get(uint64_t key, uint64_t* out) const;

    Pair* m_elem;           // 0x00
    int m_numElems;         // 0x08
    int m_hashMod;          // 0x0c
};

// src: PC_PDB_2019 0x1419eaac0
template <>
hkResult hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::get(unsigned __int64 key, unsigned __int64* out) const
{
    int it = (int)(intptr_t)findKey(key);
    if (it <= m_hashMod)
    {
        *out = m_elem[it].value;
        return hkResult(0);
    }
    return hkResult(1);
}
}   // namespace ns_hkMultiMap_get_hkMultiMapIntegralOperations

// @f4 0x1419eaba0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:525
namespace ns_hkMultiMap_getMemSize_hkMultiMapOperations {
// src: PC_PDB_2019 0x1419eaba0

struct hkMultiMapIntegralOperations
{
};

struct hkContainerHeapAllocator
{
};

template <class KEY, class VALUE, class OPS, class ALLOC>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VALUE value;
    };

    int getMemSize() const;

private:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1419eaba0
template <class KEY, class VALUE, class OPS, class ALLOC>
int hkMultiMap<KEY, VALUE, OPS, ALLOC>::getMemSize() const
{
    return (m_hashMod + 1) * (int)sizeof(Pair);
}

template class hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>;
}   // namespace ns_hkMultiMap_getMemSize_hkMultiMapOperations

// @f4 0x1419eabb0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:525
namespace ns_hkMultiMap_getMemSize_hkMultiMapIntegralOperations {
// src: PC_PDB_2019 0x1419eabb0
//
// hkMultiMap::getMemSize: the hash table keeps m_hashMod + 1 buckets of key and
// value pairs, and reports how much memory that takes.

struct hkMultiMapIntegralOperations
{
};

struct hkContainerHeapAllocator
{
};

template <class Key, class Value, class Operations, class Allocator>
class hkMultiMap
{
public:
	struct Pair
	{
		Key key;      // +0
		Value value;  // +8
	};

	int getMemSize() const;

	Pair* m_elem;     // +0
	int m_numElems;   // +8
	int m_hashMod;    // +0xc
};

template <class Key, class Value, class Operations, class Allocator>
int hkMultiMap<Key, Value, Operations, Allocator>::getMemSize() const
{
	return (m_hashMod + 1) * (int)sizeof(Pair);
}

// The unit instantiates the table for its integral key and value type.
template class hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>;
}   // namespace ns_hkMultiMap_getMemSize_hkMultiMapIntegralOperations

// @f4 0x1419eabc0  Havok/common/base/container/pointermultimap/hkMultiMap.h:145
namespace ns_hkMultiMap_getMemStart_hkMultiMapOperations {
// src: PC_PDB_2019 0x1419eabc0  void* hkMultiMap<unsigned __int64,unsigned __int64,hkMultiMapIntegralOperations,hkContainerHeapAllocator>::getMemStart() const
struct hkMultiMap_getMemStart_hkMultiMapOperations
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkMultiMap_getMemStart_hkMultiMapOperations::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkMultiMap_getMemStart_hkMultiMapOperations

// @f4 0x1419eabd0  Havok/common/base/container/pointermultimap/hkMultiMap.h:145
namespace ns_hkMultiMap_getMemStart_hkMultiMapIntegralOperations {
// src: PC_PDB_2019 0x1419eabd0  void* hkMultiMap<unsigned __int64,unsigned __int64,hkMultiMapIntegralOperations,hkContainerHeapAllocator>::getMemStart() const
struct hkMultiMap_getMemStart_hkMultiMapIntegralOperations
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkMultiMap_getMemStart_hkMultiMapIntegralOperations::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkMultiMap_getMemStart_hkMultiMapIntegralOperations

// @f4 0x1419eabe0  Havok/common/base/container/pointermultimap/hkMultiMap.h:233
namespace ns_hkMultiMap_getNext_uint64_hkMultiMapIntegralOperations {
struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

struct Container
{
    Entry* entries;
    uint8_t unknown008[0x4];
    int32_t count;
};

int64_t hkMultiMap_getNext(Container* object, int32_t it)
{
    int64_t count = object->count;
    int32_t nextIndex = it + 1;
    int64_t index = nextIndex;
    if (index <= count)
    {
        Entry* entry = object->entries + index;
        do
        {
            if (entry->value != -1)
                break;
            ++index;
            ++nextIndex;
            ++entry;
        } while (index <= count);
    }
    return nextIndex;
}
}   // namespace ns_hkMultiMap_getNext_uint64_hkMultiMapIntegralOperations

// @f4 0x1419eada0  Havok/common/base/container/pointermultimap/hkMultiMap.h:118
namespace ns_hkMultiMap_hasKey_hkMultiMapOperations {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMultiMap_findKey_hkMultiMapOperations(void*, void*, void*);

void* hkMultiMap_hasKey_hkMultiMapOperations(Object* apArg1, Object2* apArg2, void* key)
{
    apArg2->m0 = (hkMultiMap_findKey_hkMultiMapOperations(apArg1, key, key) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkMultiMap_hasKey_hkMultiMapOperations

// @f4 0x1419eadd0  Havok/common/base/container/pointermultimap/hkMultiMap.h:118
namespace ns_hkMultiMap_hasKey_hkMultiMapIntegralOperations {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMultiMap_findKey_hkMultiMapIntegralOperations(void*, void*, void*);

void* hkMultiMap_hasKey_hkMultiMapIntegralOperations(Object* apArg1, Object2* apArg2, void* key)
{
    apArg2->m0 = (hkMultiMap_findKey_hkMultiMapIntegralOperations(apArg1, key, key) <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkMultiMap_hasKey_hkMultiMapIntegralOperations

// @f4 0x1419eae20  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:184
namespace ns_hkMultiMap_insert_uint64_hkMultiMapOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Adds key/val (duplicate keys are kept).
    // src: PC_PDB_2019 0x1419eae20
    void insert(KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
        }

        m_numElems += 1;
        m_elem[i].key = key;
        m_elem[i].val = val;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};


template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::insert(unsigned __int64 key, unsigned __int64 val);
}   // namespace ns_hkMultiMap_insert_uint64_hkMultiMapOperations

// @f4 0x1419eaec0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:184
namespace ns_hkMultiMap_insert_hkMultiMapIntegralOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Adds key/val (duplicate keys are kept).
    // src: PC_PDB_2019 0x1419eaec0
    void insert(KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
        }

        m_numElems += 1;
        m_elem[i].key = key;
        m_elem[i].val = val;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};



template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::insert(unsigned __int64 key, unsigned __int64 val);
}   // namespace ns_hkMultiMap_insert_hkMultiMapIntegralOperations

// @f4 0x1419eaf80  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:486
namespace ns_hkMultiMap_isOk_hkMultiMapOperations {

template <typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Entry
    {
        KEY key;
        VAL val;
    };

    hkBool isOk() const;

    Entry* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1419eaf80
template <>
hkBool hkMultiMap<hkUint64, hkUint64, hkMultiMapOperations<hkUint64>, hkContainerHeapAllocator>::isOk() const
{
    typedef hkMultiMapOperations<hkUint64> OPS;
    for (int i = 0; i <= m_hashMod; ++i)
    {
        if (OPS::isValid(m_elem[i].key))
        {
            hkUint32 j = OPS::hash(m_elem[i].key, m_hashMod);
            while (!OPS::equal(m_elem[j].key, m_elem[i].key))
            {
                j = (j + 1) & m_hashMod;
            }
        }
    }
    return true;
}
}   // namespace ns_hkMultiMap_isOk_hkMultiMapOperations

// @f4 0x1419eb010  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:486
namespace ns_hkMultiMap_isOk_hkMultiMapIntegralOperations {


// Hashing of integer keys for hkMultiMap.
struct hkMultiMapIntegralOperations {
    static unsigned hash(uint64_t key, unsigned mod) { return (unsigned(key) * 2654435761U) & mod; }
    static uint64_t getEmptyKey() { return uint64_t(-1); }
};

// An open-addressed hash map allowing several values per key.
template <typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap {
public:
    struct Pair {
        KEY key;
        VAL value;
    };

    hkBool isOk() const;

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1419eb010
template <typename KEY, typename VAL, typename OPS, typename Allocator>
hkBool hkMultiMap<KEY, VAL, OPS, Allocator>::isOk() const
{
    // Every element must be reachable from its home bucket.
    for (int i = 0; i <= m_hashMod; ++i) {
        if (m_elem[i].key != OPS::getEmptyKey()) {
            unsigned j = OPS::hash(m_elem[i].key, m_hashMod);
            while (m_elem[j].key != m_elem[i].key)
                j = (j + 1) & m_hashMod;
        }
    }
    return true;
}

template hkBool hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::isOk() const;
}   // namespace ns_hkMultiMap_isOk_hkMultiMapIntegralOperations

// @f4 0x1419eb0d0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:416
namespace ns_hkMultiMap_remove_uint64_hkMultiMapOperations {
struct Context
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    int32_t limit;
};

uint64_t hkMultiMap_findKeyWithValue_hkMultiMapOperations(Context* context, void* arg2, void* arg3);
void hkMultiMap_remove_uint64_Dummy(Context* context, uint64_t value);

int* hkMultiMap_remove_uint64_hkMultiMapOperations(Context* context, int* outFlag, void* key, void* val)
{
    uint64_t result = hkMultiMap_findKeyWithValue_hkMultiMapOperations(context, key, val);
    if ((int32_t)result <= context->limit)
    {
        hkMultiMap_remove_uint64_Dummy(context, result);
        *outFlag = 0;
        return outFlag;
    }
    *outFlag = 1;
    return outFlag;
}
}   // namespace ns_hkMultiMap_remove_uint64_hkMultiMapOperations

// @f4 0x1419eb130  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:404
namespace ns_hkMultiMap_remove_uint64_hkMultiMapOperations_2 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    Iterator findKey(KEY key) const;

    bool isValid(Iterator it) const { return static_cast<int>(reinterpret_cast<hkUlong>(it)) <= m_hashMod; }

    VAL getValue(Iterator it) const { return m_elem[static_cast<int>(reinterpret_cast<hkUlong>(it))].val; }

    void remove(Iterator it);

    // Removes one entry with key.
    // src: PC_PDB_2019 0x1419eb130
    hkResult remove(KEY key)
    {
        Iterator it = findKey(key);
        if (isValid(it))
        {
            remove(it);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};


template hkResult hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::remove(unsigned __int64 key);
}   // namespace ns_hkMultiMap_remove_uint64_hkMultiMapOperations_2

// @f4 0x1419eb180  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:337
namespace ns_hkMultiMap_remove_hkMultiMapOperations_Dummy {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1419eb180
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};


template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::remove(Dummy* it);
}   // namespace ns_hkMultiMap_remove_hkMultiMapOperations_Dummy

// @f4 0x1419eb270  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:416
namespace ns_hkMultiMap_remove_uint64_hkMultiMapIntegralOperations {
extern "C" void* hkMultiMap_findKeyWithValue_hkMultiMapIntegralOperations(void*, unsigned __int64, unsigned __int64);
extern "C" void hkMultiMap_remove_hkMultiMapIntegralOperations_Dummy(void*, void*);

struct hkResult { int m_value; };
struct Map
{
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkResult remove(unsigned __int64 key, unsigned __int64 val);
};

// src: PC_PDB_2019 0x1419eb270
hkResult Map::remove(unsigned __int64 key, unsigned __int64 val)
{
    hkResult r;
    void* found = hkMultiMap_findKeyWithValue_hkMultiMapIntegralOperations(this, key, val);
    if ((int)(__int64)found <= m_hashMod)
    {
        hkMultiMap_remove_hkMultiMapIntegralOperations_Dummy(this, found);
        r.m_value = 0;
    }
    else
        r.m_value = 1;
    return r;
}
}   // namespace ns_hkMultiMap_remove_uint64_hkMultiMapIntegralOperations

// @f4 0x1419eb2d0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:404
namespace ns_hkMultiMap_remove_uint64_hkMultiMapIntegralOperations_2 {
struct LookupTable {
    uint8_t unk00[0xc];
    int count;
};

int64_t hkMultiMap_findKey_hkMultiMapIntegralOperations(LookupTable* table, const void* key);
void hkMultiMap_remove_hkMultiMapIntegralOperations_Dummy(LookupTable* table, int64_t index);

int* hkMultiMap_remove_uint64_hkMultiMapIntegralOperations(LookupTable* table, int* result, const void* key)
{
    int64_t index = hkMultiMap_findKey_hkMultiMapIntegralOperations(table, key);
    if ((int)index <= table->count)
    {
        hkMultiMap_remove_hkMultiMapIntegralOperations_Dummy(table, index);
        *result = 0;
        return result;
    }
    *result = 1;
    return result;
}
}   // namespace ns_hkMultiMap_remove_uint64_hkMultiMapIntegralOperations_2

// @f4 0x1419eb320  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:337
namespace ns_hkMultiMap_remove_hkMultiMapIntegralOperations_Dummy {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x1419eb320
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};



template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::remove(Dummy* it);
}   // namespace ns_hkMultiMap_remove_hkMultiMapIntegralOperations_Dummy

// @f4 0x1419eb410  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:103
void hkMultiMap_remove_uint64_Dummy(__int64, int, __int64);

int hkMultiMap_removeAll(__int64 self, __int64 key)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    unsigned int v1009;
    __int64 v1010;
    unsigned int v1011;
    unsigned int v1012;
    __int64 v1013;
    unsigned int v1014;
    __int64 v1015;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1033;
    __int64 v1034;
    __int64 v1035;
    unsigned int v1039;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(self))));
    v1006 = (__int64)((__int64)(key));
    v1007 = (__int64)((__int64)(self));
    v1008 = (__int64)((unsigned __int64)(v1006) >> (unsigned char)4);
    v1009 = (unsigned int)((unsigned int)0);
    v1010 = (__int64)((__int64)(key));
    v1011 = (unsigned int)((unsigned int)(v1008) * (unsigned int)(-1640531535));
    v1012 = (unsigned int)(v1011 & (unsigned int)*(int*)((char*)((__int64)(self)) + 12));
    v1013 = (unsigned int)(v1012);
    v1014 = (unsigned int)(v1013);
    v1015 = (unsigned int)(v1012);
    v1016 = (__int64)(v1013 + v1013);
    if ((__int64)*(__int64*)((char*)(v1005) + (v1016)*8) != (__int64)(-1)) {
        do {
            v1017 = (__int64)(v1015);
            v1018 = (__int64)(v1017 + v1017);
            if ((__int64)*(__int64*)((char*)(v1005) + (v1018)*8) == v1010) {
                v1019 = (__int64)(v1007);
                hkMultiMap_remove_uint64_Dummy((__int64)(v1019), (int)((int)(v1015)), (__int64)(v1005));
                v1009 = (unsigned int)(v1009 + (unsigned int)1);
                v1014 = (unsigned int)(v1012);
            } else {
                v1033 = (unsigned int)(v1014 + (unsigned int)1);
                v1014 = (unsigned int)(v1033 & (unsigned int)*(int*)((char*)(v1007) + 12));
            }
            v1005 = (__int64)(*(__int64*)((char*)(v1007)));
            v1034 = (unsigned int)(v1014);
            v1015 = (unsigned int)(v1014);
            v1035 = (__int64)(v1034 + v1034);
        } while ((__int64)*(__int64*)((char*)(v1005) + (v1035)*8) != (__int64)(-1));
    }
    v1039 = (unsigned int)(v1009);
    return (int)((int)(v1039));
}

// @f4 0x1419eb4a0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:103
// src: PC_PDB_2019 0x1419eb4a0
// hkMultiMap<hkUint64, hkUint64>::removeAll: removes every value stored under a key and returns how many went.
// The probe restarts from the key's home slot after each removal, since remove() shifts later entries back.

typedef unsigned __int64 hkUint64;
typedef unsigned __int64 hkUlong;

// src: Havok (hkMultiMap iterator type)
class Dummy;


// src: Havok (hkContainerHeapAllocator)


template <typename KEY, typename VAL, typename OPS, typename Allocator>
int hkMultiMap<KEY, VAL, OPS, Allocator>::removeAll(KEY key)
{
    int numRemoved = 0;
    unsigned int start = OPS::hash(key, m_hashMod);
    unsigned int i = start;
    while (OPS::isValid(m_elem[i].key))
    {
        if (OPS::equal(m_elem[i].key, key))
        {
            remove(Iterator(hkUlong(i)));
            numRemoved++;
            i = start;
        }
        else
        {
            i = (i + 1) & m_hashMod;
        }
    }
    return numRemoved;
}

template int hkMultiMap<hkUint64, hkUint64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::removeAll(hkUint64);

// @f4 0x1419eb530  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:428
namespace ns_hkMultiMap_reserve_hkMultiMapOperations {
// src: PDB 1.10.155 (names and layouts of this function and its classes)
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)




template <typename KEY, typename VALUE, typename OPERATIONS, typename ALLOCATOR>
class hkMultiMap
{
protected:
    hkResult resizeTable(int tableSize);
    friend void hkMultiMap_reserve(hkMultiMap* object, int numElements);
};

void hkMultiMap_reserve(hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>* object, int numElements)
{
    int tableSize = 4;
    while (tableSize < numElements * 3)
        tableSize *= 2;
    object->resizeTable(tableSize);
}
}   // namespace ns_hkMultiMap_reserve_hkMultiMapOperations

// @f4 0x1419eb560  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:428
namespace ns_hkMultiMap_reserve_hkMultiMapIntegralOperations {
// src: PC_PDB_2019 0x1419eb560




template <typename KEY, typename VALUE, typename OPS, typename ALLOC>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY m_key;
        VALUE m_value;
    };

    void reserve(int numElements);

protected:
    hkResult resizeTable(int newSize);

private:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// Sizes the table for the given element count, keeping it at most one third full.
template <typename KEY, typename VALUE, typename OPS, typename ALLOC>
void hkMultiMap<KEY, VALUE, OPS, ALLOC>::reserve(int numElements)
{
    int newSize = 4;
    while (newSize < numElements * 3)
    {
        newSize *= 2;
    }
    resizeTable(newSize);
}

template void hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::reserve(int numElements);
}   // namespace ns_hkMultiMap_reserve_hkMultiMapIntegralOperations

// @f4 0x1419eb590  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:442
namespace ns_hkMultiMap_resizeTable_uint64_hkMultiMapOperations {
// src: PC_PDB_2019 0x1419eb590


template <typename K, typename V, typename OPS, typename A>
class hkMultiMap
{
public:
    typedef struct { K key; V val; } Pair;
    void insert(K key, V val);
protected:
    hkResult resizeTable(int newcap);
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

typedef hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator> MM;

hkResult MM::resizeTable(int newcap)
{
    hkMemoryAllocator& alloc = hkContainerHeapAllocator::s_alloc;
    int flags = m_numElems;
    int hashMod = m_hashMod;
    MM::Pair* oldElem = m_elem;
    flags &= 0x80000000;
    int oldCap = hashMod + 1;
    MM::Pair* fresh = (MM::Pair*)alloc.blockAlloc(newcap * 16);
    if (!fresh) return HK_FAILURE;
    m_elem = fresh;
    for (int i = 0; i < newcap; ++i)
        m_elem[i].key = 0xffffffffffffffffULL;
    m_numElems = 0;
    m_hashMod = newcap - 1;
    for (int i = 0; i < oldCap; ++i)
    {
        if (oldElem[i].key != 0xffffffffffffffffULL)
            insert(oldElem[i].key, oldElem[i].val);
    }
    if (!flags)
        alloc.blockFree(oldElem, oldCap * 16);
    return HK_SUCCESS;
}
}   // namespace ns_hkMultiMap_resizeTable_uint64_hkMultiMapOperations

// @f4 0x1419eb6a0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:442
namespace ns_hkMultiMap_resizeTable_hkMultiMapIntegralOperations {
// src: PC_PDB_2019 0x1419eb6a0 hkMultiMap<u64,u64,...>::resizeTable
struct hkResult { int res; };
struct hkAllocObj;
struct hkAllocVT { void* v0; void* (*bufAlloc)(hkAllocObj*, int); void (*bufFree)(hkAllocObj*, void*, int); };
struct hkAllocObj { hkAllocVT* vt; };
extern hkAllocObj hkContainerHeapAllocator_s_alloc;
struct hkPair { uint64_t key; uint64_t value; };
struct hkMultiMapU64 { hkPair* m_elem; int m_numElems; int m_hashMod; };
void hkMultiMap_insert_hkMultiMapIntegralOperations(hkMultiMapU64* self, uint64_t key, uint64_t value);
hkResult* hkMultiMap_resizeTable_uint64(hkMultiMapU64* self, hkResult* ret, int newcap)
{
  int numElems = self->m_numElems & 0x80000000;
  int oldcap = self->m_hashMod + 1;
  hkPair* oldElem = self->m_elem;
  hkPair* e = (hkPair*)hkContainerHeapAllocator_s_alloc.vt->bufAlloc(&hkContainerHeapAllocator_s_alloc, newcap * 16);
  if (!e) { ret->res = 1; return ret; }
  self->m_elem = e;
  for (int i = 0; i < newcap; i++) self->m_elem[i].key = (uint64_t)-1;
  self->m_numElems = 0;
  self->m_hashMod = newcap - 1;
  for (int i = 0; i < oldcap; i++) {
    if (oldElem[i].key != (uint64_t)-1) hkMultiMap_insert_hkMultiMapIntegralOperations(self, oldElem[i].key, oldElem[i].value);
  }
  if (!numElems) hkContainerHeapAllocator_s_alloc.vt->bufFree(&hkContainerHeapAllocator_s_alloc, oldElem, oldcap * 16);
  ret->res = 0;
  return ret;
}
}   // namespace ns_hkMultiMap_resizeTable_hkMultiMapIntegralOperations

// @f4 0x1419eb830  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:212
namespace ns_hkMultiMap_tryInsert_hkMultiMapOperations {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Adds key/val; fails when the table cannot grow.
    // src: PC_PDB_2019 0x1419eb830
    hkResult tryInsert(KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                hkResult res = resizeTable(m_hashMod + m_hashMod + 2);
                if (res != HK_SUCCESS)
                {
                    return HK_FAILURE;
                }
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
        }

        m_numElems += 1;
        m_elem[i].key = key;
        m_elem[i].val = val;
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};


template hkResult hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapOperations<unsigned __int64>, hkContainerHeapAllocator>::tryInsert(unsigned __int64 key, unsigned __int64 val);
}   // namespace ns_hkMultiMap_tryInsert_hkMultiMapOperations

// @f4 0x1419eb900  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:212
namespace ns_hkMultiMap_tryInsert_hkMultiMapIntegralOperations {

struct hkResult
{
    int m_enum;
};

template <typename K, typename V, typename Ops, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        uint64_t key;
        uint64_t value;
    };

    hkResult tryInsert(uint64_t key, uint64_t val);

protected:
    hkResult resizeTable(int newCap);

    Pair* m_elem;           // 0x00
    int m_numElems;         // 0x08
    int m_hashMod;          // 0x0c
};

// src: PC_PDB_2019 0x1419eb900
template <>
hkResult hkMultiMap<unsigned __int64, unsigned __int64, hkMultiMapIntegralOperations, hkContainerHeapAllocator>::tryInsert(unsigned __int64 key, unsigned __int64 val)
{
    if ((m_numElems & 0x7fffffff) * 2 > m_hashMod)
    {
        hkResult res = resizeTable(m_hashMod * 2 + 2);
        if (res.m_enum != 0)
        {
            hkResult fail = { 1 };
            return fail;
        }
    }
    uint32_t i = ((uint32_t)key * 0x9e3779b1u) & m_hashMod;
    while (m_elem[i].key != (uint64_t)-1)
        i = (i + 1) & m_hashMod;
    m_numElems++;
    m_elem[i].key = key;
    m_elem[i].value = val;
    hkResult ok = { 0 };
    return ok;
}
}   // namespace ns_hkMultiMap_tryInsert_hkMultiMapIntegralOperations
