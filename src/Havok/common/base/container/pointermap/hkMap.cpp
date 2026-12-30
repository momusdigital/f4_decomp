// Functions of Havok/common/base/container/pointermap/hkMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1416dc500  Havok/common/base/math/functions/sse/hkssemathfuncs.inl:823
int hkMath_max2_int_int_hkMap(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}

// @f4 0x1416dc510  Havok/common/base/container/pointermap/hkMap.h:220
void hkMapBase_ctor_uint64(void*);

void* hkMap_ctor_uint64(void* apArg1)
{
    hkMapBase_ctor_uint64(apArg1);
    return apArg1;
}

// @f4 0x1416dc550  Havok/common/base/container/pointermap/hkMap.cxx:33
namespace ns_hkMapBase_ctor_uint64 {
void hkMapBase_init_uint64(void*);

void* hkMapBase_ctor_uint64(void* apArg1)
{
    hkMapBase_init_uint64(apArg1);
    return apArg1;
}
}   // namespace ns_hkMapBase_ctor_uint64

// @f4 0x1416dc570  Havok/common/base/container/pointermap/hkMap.cxx:81
struct U64MapBase
{
    void hkMapBase_dtor_uint64();
};

void U64MapBase::hkMapBase_dtor_uint64()
{
}

// @f4 0x1416dc580  Havok/common/base/container/pointermap/hkMap.h:208
namespace ns_hkMap_operator_new_hkMapOperations {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMap_operator_new_hkMapOperations()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMap_operator_new_hkMapOperations

// @f4 0x1416dc5c0  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_operator_new_hkMapOperations {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMapBase_operator_new_hkMapOperations()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMapBase_operator_new_hkMapOperations

// @f4 0x1416dc610  Havok/common/base/container/pointermap/hkMap.h:208
namespace ns_hkMap_operator_delete_hkMapOperations {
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

void hkMap_operator_delete_hkMapOperations(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMap_operator_delete_hkMapOperations

// @f4 0x1416dc660  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_operator_delete_hkMapOperations {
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

void hkMapBase_operator_delete_hkMapOperations(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMapBase_operator_delete_hkMapOperations

// @f4 0x1416dc6e0  Havok/common/base/container/pointermap/hkMap.cxx:56
void hkMapBase_clear_uint64(int64_t *self)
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

// @f4 0x1416dc710  Havok/common/base/container/pointermap/hkMap.cxx:67
namespace ns_hkMapBase_clearAndDeallocate_uint64 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/PointerMap/hkMap.h and hkMap.cxx,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h



template <typename KEY, typename VAL, typename OPS>
class hkMapBase
{
public:
    // src: PC_PDB_2019 0x1416dc6e0
    void clear();
    // src: PC_PDB_2019 0x1416dc710
    void clearAndDeallocate(hkMemoryAllocator& alloc);

protected:
    enum
    {
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    struct Pair
    {
        KEY key;
        VAL val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1416dc710 (function name)
template <typename KEY, typename VAL, typename OPS>
void hkMapBase<KEY, VAL, OPS>::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_numElems & DONT_DEALLOCATE_FLAG) == 0)
    {
        alloc.blockFree(m_elem, sizeof(Pair) * (m_hashMod + 1));
    }
    m_elem = 0;
    m_numElems = 0;
    m_hashMod = -1;
}

template void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::clearAndDeallocate(
    hkMemoryAllocator& alloc);
}   // namespace ns_hkMapBase_clearAndDeallocate_uint64

// @f4 0x1416dc770  Havok/common/base/container/pointermap/hkMap.cxx:149
namespace ns_hkMapBase_findKey_uint64 {
uint64_t hkMapBase_findKey_uint64(int64_t *self,uint64_t key)
{
  uint32_t value1;
  uint64_t value2;
  uint32_t value3;

  value1 = *(uint32_t *)((int64_t)self + 0xc);
  if (0 < (int)value1) {
    value3 = (int)(key >> 4) * -0x61c8864f & value1;
    value2 = *(uint64_t *)(*self + (uint64_t)value3 * 0x10);
    while (value2 != 0xffffffffffffffff) {
      if (value2 == key) {
        return (uint64_t)value3;
      }
      value3 = value3 + 1 & value1;
      value2 = *(uint64_t *)(*self + (uint64_t)value3 * 0x10);
    }
  }
  return (int64_t)(int)(value1 + 1);
}
}   // namespace ns_hkMapBase_findKey_uint64

// @f4 0x1416dc7d0  Havok/common/base/container/pointermap/hkMap.h:248
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_findOrInsertKey(void*, void*, void*, void*);

void hkMap_findOrInsertKey_uint64(void* apArg1, void* apArg2, void* apArg3)
{
    hkMapBase_findOrInsertKey(apArg1, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}

// @f4 0x1416dc7f0  Havok/common/base/container/pointermap/hkMap.cxx:167
namespace ns_hkMapBase_findOrInsertKey_uint64 {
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

    Dummy* findOrInsertKey(hkMemoryAllocator& alloc, K key, V val);

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int numElems);

public:
    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1416dc7f0
template <>
Dummy* hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::findOrInsertKey(hkMemoryAllocator& alloc, unsigned __int64 key, unsigned __int64 val)
{
    if (((m_numElems & 0x7fffffff) * 2) > m_hashMod)
        resizeTable(alloc, m_hashMod * 2 + 2);
    unsigned int i = (((unsigned int)(key >> 4)) * 0x9e3779b1u) & m_hashMod;
    while (m_elem[i].key != key)
    {
        if (m_elem[i].key == (unsigned __int64)-1)
        {
            m_elem[i].key = key;
            m_elem[i].value = val;
            m_numElems++;
            return (Dummy*)(size_t)i;
        }
        i = (i + 1) & m_hashMod;
    }
    return (Dummy*)(size_t)i;
}
}   // namespace ns_hkMapBase_findOrInsertKey_uint64

// @f4 0x1416dc8b0  Havok/common/base/container/pointermap/hkMap.cxx:200
namespace ns_hkMapBase_get_uint64 {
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


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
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
    // src: PC_PDB_2019 0x1416dc8b0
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

template hkResult hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::get(unsigned __int64 key, unsigned __int64* out) const;
}   // namespace ns_hkMapBase_get_uint64

// @f4 0x1416dc940  Havok/common/base/container/pointermap/hkMap.cxx:423
namespace ns_hkMapBase_getMemSize {

// Open-addressed hash map storage: m_hashMod + 1 slots of key/value pairs.
template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V val;
    };

    int getMemSize() const;

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x1416dc940
// Bytes used by the slot array (capacity is m_hashMod + 1).
template <>
int hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::getMemSize() const
{
    return (m_hashMod + 1) * static_cast<int>(sizeof(Pair));
}
}   // namespace ns_hkMapBase_getMemSize

// @f4 0x1416dc950  Havok/common/base/container/pointermap/hkMap.h:149
namespace ns_hkMapBase_getMemStart {
// src: PC_PDB_2019 0x1416dc950  hkMapBase::operator new
struct hkMapBase
{
    void* ptr;                // 0x00
    void* getPtr() const;
};

void* hkMapBase::getPtr() const
{
    return ptr;
}
}   // namespace ns_hkMapBase_getMemStart

// @f4 0x1416dc960  Havok/common/base/container/pointermap/hkMap.h:140
// Object whose flags word lives at offset 8.
struct Unk {
    void* unk00;
    uint32_t unk08;
};

// Returns the flags word with the top bit cleared.
uint32_t hkMapBase_getSize(Unk* obj) {
    return obj->unk08 & ~(1u << 31);
}

// @f4 0x1416dc970  Havok/common/base/container/pointermap/hkMap.cxx:410
uint32_t hkMapBase_getSizeInBytesFor(int count)
{
    int needed = count + count;
    int capacity = 8;
    while (capacity < needed)
        capacity += capacity;
    return (uint32_t)capacity << 4;
}

// @f4 0x1416dc990  Havok/common/base/container/pointermap/hkMap.cxx:212
namespace ns_hkMapBase_getWithDefault_uint64 {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    // The value stored for key, or def when key is absent.
    // src: PC_PDB_2019 0x1416dc990
    VAL getWithDefault(KEY key, VAL def) const
    {
        if (m_hashMod > 0)
        {
            for (hkUint32 i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
            {
                if (OPS::equal(m_elem[i].key, key))
                {
                    return m_elem[i].val;
                }
            }
        }
        return def;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template unsigned __int64 hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::getWithDefault(
    unsigned __int64 key, unsigned __int64 def) const;
}   // namespace ns_hkMapBase_getWithDefault_uint64

// @f4 0x1416dc9f0  Havok/common/base/container/pointermap/hkMap.h:17
uint32_t hkMapOperations_unsigned_int64_hash(uint64_t value, uint32_t mask)
{
    uint32_t mixed = (uint32_t)(value >> 4) * 0x9e3779b1u;
    return mixed & mask;
}

// @f4 0x1416dca00  Havok/common/base/container/pointermap/hkMap.cxx:39
namespace ns_hkMapBase_init_uint64 {
struct FreeEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct IndexPool
{
    FreeEntry* entries;
    uint32_t unk08;
    uint32_t unk0c;
};

void hkMapBase_init_uint64(IndexPool* pool, FreeEntry* ptr, uint32_t sizeInBytes)
{
    pool->entries = ptr;
    int count = (int)(sizeInBytes >> 4);
    pool->unk08 = 0x80000000;
    pool->unk0c = count - 1;
    for (int i = 0; i < count; ++i)
        pool->entries[i].unk00 = 0xffffffffffffffff;
}
}   // namespace ns_hkMapBase_init_uint64

// @f4 0x1416dca50  Havok/common/base/container/pointermap/hkMap.cxx:87
namespace ns_hkMapBase_insert_uint64 {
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


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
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
    // Inserts or overwrites key; returns whether the key was new.
    // src: PC_PDB_2019 0x1416dca50
    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(alloc, m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        hkBool32 isNewKey = true;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            if (OPS::equal(m_elem[i].key, key))
            {
                isNewKey = false;
                break;
            }
        }

        m_numElems += isNewKey;

        m_elem[i].key = key;
        m_elem[i].val = val;
        return isNewKey;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkUint32 hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::insert(hkMemoryAllocator& alloc, unsigned __int64 key, unsigned __int64 val);
}   // namespace ns_hkMapBase_insert_uint64

// @f4 0x1416dcb20  Havok/common/base/container/pointermap/hkMap.cxx:371
namespace ns_hkMapBase_isOk_uint64 {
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


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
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

    // Checks that every entry can be reached from its hash.
    // src: PC_PDB_2019 0x1416dcb20
    hkBool isOk() const
    {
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

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkBool hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::isOk() const;
}   // namespace ns_hkMapBase_isOk_uint64

// @f4 0x1416dcbc0  Havok/common/base/container/pointermap/hkMap.cxx:304
namespace ns_hkMapBase_remove_uint64_hkMapOperations {
struct LookupTable {
    uint8_t unk00[0xc];
    int count;
};

int64_t hkMapBase_findKey_uint64(LookupTable* table, const void* key);
void hkMapBase_remove_uint64_Dummy(LookupTable* table, int64_t index);

int* hkMapBase_remove_uint64_hkMapOperations(LookupTable* table, int* result, const void* key)
{
    int64_t index = hkMapBase_findKey_uint64(table, key);
    if ((int)index <= table->count)
    {
        hkMapBase_remove_uint64_Dummy(table, index);
        *result = 0;
        return result;
    }
    *result = 1;
    return result;
}
}   // namespace ns_hkMapBase_remove_uint64_hkMapOperations

// @f4 0x1416dcc10  Havok/common/base/container/pointermap/hkMap.cxx:236
namespace ns_hkMapBase_remove_uint64_Dummy {
class Dummy;
template <class KEY, class VAL, class OPS = hkMapOperations<KEY> >
class hkMapBase {
public:
    typedef Dummy* Iterator;
    void remove(Iterator it);
    struct Pair { KEY key; VAL val; };
    Pair* m_elem;     // 00
    int m_numElems;   // 08
    int m_hashMod;    // 0c
};

// src: PC_PDB_2019 0x1416dcc10
template <>
void hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::remove(Iterator it) {
    unsigned i = static_cast<unsigned>(reinterpret_cast<uintptr_t>(it));
    --m_numElems;
    hkMapOperations<unsigned __int64>::invalidate(m_elem[i].key);
    unsigned lo = (i + m_hashMod) & m_hashMod;
    while (hkMapOperations<unsigned __int64>::isValid(m_elem[lo].key))
        lo = (lo + m_hashMod) & m_hashMod;
    lo = (lo + 1) & m_hashMod;
    unsigned empty = i;
    for (i = (i + 1) & m_hashMod; hkMapOperations<unsigned __int64>::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
        unsigned hash = hkMapOperations<unsigned __int64>::hash(m_elem[i].key, m_hashMod);
        if ((i >= lo) && (hash > empty))
            continue;
        else if ((i < empty) && (hash > empty || hash <= i))
            continue;
        else if (hash > empty && hash < lo)
            continue;
        m_elem[empty].key = m_elem[i].key;
        m_elem[empty].val = m_elem[i].val;
        hkMapOperations<unsigned __int64>::invalidate(m_elem[i].key);
        empty = i;
    }
}
}   // namespace ns_hkMapBase_remove_uint64_Dummy

// @f4 0x1416dcd00  Havok/common/base/container/pointermap/hkMap.cxx:316
namespace ns_hkMapBase_reserve_uint64 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)




template <typename K, typename V, typename Ops>
struct hkMapBase;

void hkMapBase_reserve_uint64(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t>>* object, hkMemoryAllocator& allocator, int count);

template <typename K, typename V, typename Ops>
struct hkMapBase
{
    friend void hkMapBase_reserve_uint64(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t>>* object, hkMemoryAllocator& allocator, int count);
protected:
    hkResult resizeTable(hkMemoryAllocator& allocator, int capacity);
};

void hkMapBase_reserve_uint64(hkMapBase<uint64_t, uint64_t, hkMapOperations<uint64_t>>* object, hkMemoryAllocator& alloc, int numElements)
{
    int doubled = numElements + numElements;
    int capacity = 8;
    if (doubled > capacity)
    {
        do
        {
            capacity += capacity;
        } while (capacity < doubled);
    }
    object->resizeTable(alloc, capacity);
}
}   // namespace ns_hkMapBase_reserve_uint64

// @f4 0x1416dcd30  Havok/common/base/container/pointermap/hkMap.cxx:328
namespace ns_hkMapBase_resizeTable_uint64 {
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


template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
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

    hkUint32 insert(hkMemoryAllocator& alloc, KEY key, VAL val);

    // Rehashes into a new table of max(newcap, 8) slots.
    // src: PC_PDB_2019 0x1416dcd30
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap)
    {
        newcap = hkMath::max2(newcap, static_cast<int>(s_minimumCapacity));
        Pair* oldelem = m_elem;
        int dontDeallocate = m_numElems & static_cast<int>(DONT_DEALLOCATE_FLAG);
        int oldcap = m_hashMod + 1;
        Pair* newelem = static_cast<Pair*>(alloc.blockAlloc(static_cast<int>(sizeof(Pair)) * newcap));
        if (newelem == 0)
        {
            return HK_FAILURE;
        }
        m_elem = newelem;
        for (int i = 0; i < newcap; i++)
        {
            OPS::invalidate(m_elem[i].key);
        }
        m_numElems = 0;
        m_hashMod = newcap - 1;
        for (int i = 0; i < oldcap; i++)
        {
            if (OPS::isValid(oldelem[i].key))
            {
                insert(alloc, oldelem[i].key, oldelem[i].val);
            }
        }
        if (dontDeallocate == 0)
        {
            alloc.blockFree(oldelem, static_cast<int>(sizeof(Pair)) * oldcap);
        }
        return HK_SUCCESS;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template hkResult hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >::resizeTable(hkMemoryAllocator& alloc, int newcap);
}   // namespace ns_hkMapBase_resizeTable_uint64

// @f4 0x1416dce90  Havok/common/base/container/pointermap/hkMap.h:243
namespace ns_hkMap_tryInsert_uint64 {
extern uint8_t hkContainerHeapAllocator_s_alloc[];
extern void hkMapBase_tryInsert_uint64(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hkMap_tryInsert_uint64(uint64_t self,uint64_t key,uint64_t val,uint64_t res)
{
  hkMapBase_tryInsert_uint64((uint64_t)(self), (uint64_t)(hkContainerHeapAllocator_s_alloc), (uint64_t)(key), (uint64_t)(val), (uint64_t)(res));
  return;
}
}   // namespace ns_hkMap_tryInsert_uint64

// @f4 0x1416dceb0  Havok/common/base/container/pointermap/hkMap.cxx:124
namespace ns_hkMapBase_tryInsert_uint64 {
struct Map {
    uint64_t unk00;
    int32_t bucketCount;
    int32_t itemCount;
};

extern int* hkMapBase_resizeTable_uint64(Map* map, int* local, void* key, int32_t newSize);
extern int hkMapBase_insert_uint64(Map* map, void* key, void* arg3, void* arg4);

int hkMapBase_tryInsert_uint64(Map* map, void* alloc, void* key, void* val, int* res)
{
    int32_t capacity = (map->bucketCount & 0x7fffffff) * 2;
    int32_t count = map->itemCount;
    if (capacity > count)
    {
        int local;
        int value = *hkMapBase_resizeTable_uint64(map, &local, alloc, count * 2 + 2);
        *res = value;
        if (value != 0)
            return 0;
    }
    else
    {
        *res = 0;
    }
    return hkMapBase_insert_uint64(map, alloc, key, val);
}
}   // namespace ns_hkMapBase_tryInsert_uint64
