// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <cstdint>
#include "havok_base.h"
#include <string.h>
#include "shared/HashSlot.h"
#include "shared/ValueBuffer.h"
#include "shared/hkDataObject_Handle.h"
#include "shared/hkDataClass.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "types/hkBool.h"
#include "types/hkDataClassImpl.h"
#include "types/hkDataObjectImpl.h"

// @f4 0x1417f2020
namespace ns_SeenObjects_dtor {
struct SeenObjects;
struct hkMemoryAllocator;
struct hkDataRefCounted;

struct hkMemoryAllocator {
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void deallocate(void* ptr, unsigned int bytes);
};

struct hkDataRefCounted {
    virtual void release(int);
    uint16_t m8;
    uint8_t pada[0x2];
    int m_count;
};

struct SeenObjects {
    uint8_t pad0[0x10];
    void* m_objects_m_data;
    int m_objects_m_size;
    int m_objects_m_capacityAndFlags;
    uint8_t pad20[0x8];
    void* m_cachedObjects_m_data;
    int m_cachedObjects_m_size;
    int m_cachedObjects_m_capacityAndFlags;
    void* m_classes_m_data;
    int m_classes_m_size;
    int m_classes_m_capacityAndFlags;
    uint8_t m48;
};

extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
extern "C" void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*) throw();
extern "C" void hkMapBase_hkDataObject_Handle_int_HandleOps_clearAndDeallocate(SeenObjects*, void*) throw();

void SeenObjects_dtor(SeenObjects* apArg1)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor((uint8_t*)apArg1 + 0x48);
    int value2 = apArg1->m_classes_m_capacityAndFlags;
    apArg1->m_classes_m_size = 0;
    if (value2 >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->deallocate(apArg1->m_classes_m_data, (value2 & 0x3fffffff) * 8);
    apArg1->m_classes_m_data = 0;
    (&apArg1->m_classes_m_capacityAndFlags)[0] = 0x80000000;

    int count = apArg1->m_cachedObjects_m_size;
    void** entries = (void**)apArg1->m_cachedObjects_m_data;
    for (int64_t index = (int64_t)(count - 1); index >= 0; --index)
    {
        hkDataRefCounted* entry = (hkDataRefCounted*)entries[index];
        if (entry)
        {
            entry->m8 += 0xffff;
            if (--entry->m_count == 0)
                entry->release(1);
        }
    }

    int value12 = apArg1->m_cachedObjects_m_capacityAndFlags;
    apArg1->m_cachedObjects_m_size = 0;
    if (value12 >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->deallocate(apArg1->m_cachedObjects_m_data, (value12 & 0x3fffffff) * 8);
    apArg1->m_cachedObjects_m_data = 0;
    (&apArg1->m_cachedObjects_m_capacityAndFlags)[0] = 0x80000000;

    int value14 = apArg1->m_objects_m_capacityAndFlags;
    apArg1->m_objects_m_size = 0;
    if (value14 >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->deallocate(apArg1->m_objects_m_data, (value14 & 0x3fffffff) * 16);
    apArg1->m_objects_m_data = 0;
    apArg1->m_objects_m_capacityAndFlags = 0x80000000;

    hkMapBase_hkDataObject_Handle_int_HandleOps_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
}
}   // namespace ns_SeenObjects_dtor

// @f4 0x1417f2150  Havok/common/base/container/pointermap/hkMap.h:208
namespace ns_hkMap_operator_new_int_HandleOps {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};



template<typename T> class hkThreadLocalData;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMap_operator_new_int_HandleOps()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMap_operator_new_int_HandleOps

// @f4 0x1417f2190  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_operator_new {
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};



template<typename T> class hkThreadLocalData;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;




void* hkMapBase_hkDataObject_Handle_int_HandleOps_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x10);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_operator_new

// @f4 0x1417f21e0  Havok/common/base/container/pointermap/hkMap.h:208
namespace ns_hkMap_operator_delete_int_HandleOps {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};


template<typename T> class hkThreadLocalData;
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

void hkMap_operator_delete_int_HandleOps(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMap_operator_delete_int_HandleOps

// @f4 0x1417f2230  Havok/common/base/container/pointermap/hkMap.h:57
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};


template<typename T> class hkThreadLocalData;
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

void hkMapBase_hkDataObject_Handle_int_HandleOps_operator_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_operator_delete

// @f4 0x1417f2270  Havok/common/serialize/data/hkDataObject.h:347
namespace ns_hkDataClass_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkDataClass_operator_delete(int64_t p)
{
  int64_t value1;

  if (p != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(p), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkDataClass_operator_delete

// @f4 0x1417f22f0
namespace ns_hkDataClass_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

int64_t hkDataClass_scalar_deleting_dtor(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if (((argument2 & 1) != 0) && (argument1 != 0)) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkDataClass_scalar_deleting_dtor

// @f4 0x1417f2370  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkDataClass_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class hkMemoryAllocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

void hkArrayBase_hkDataClass_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        alloc->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkDataClass_clearAndDeallocate

// @f4 0x1417f23d0  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkDataObject_expandOne_hkXmlTagfileWriter {
struct hkDataObject
{
    uint64_t m_impl;
};

struct Array
{
    hkDataObject* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

hkDataObject* hkArrayBase_hkDataObject_expandOne(Array* array, void* alloc)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(alloc, array, sizeof(hkDataObject));
    hkDataObject* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->m_impl = 0;
    return array->entries + array->count++;
}
}   // namespace ns_hkArrayBase_hkDataObject_expandOne_hkXmlTagfileWriter

// @f4 0x1417f2430  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkDataClass_pushBack {
struct Object;
struct hkDataClass;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct hkDataClass
{
    hkDataClassImpl* m_impl; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

void hkArrayUtil_reserveMore(void*, Object*, int);

void hkArrayBase_hkDataClass_pushBack(Object* apArg1, void* alloc, hkDataClass* t)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        hkArrayUtil_reserveMore(alloc, apArg1, 8);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 8) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 8);
        sub->m0 = t->m_impl;
    }
    ++apArg1->m8;
}
}   // namespace ns_hkArrayBase_hkDataClass_pushBack

// @f4 0x1417f2490  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkDataClass_MemberInfo_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x1417f24e0  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkDataClass_MemberInfo_setSize {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x1417f24e0
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


class hkTypeManager
{
public:
    struct Type;
};

struct hkDataClass_MemberInfo
{
    hkDataClass_MemberInfo() : m_name(0), m_owner(0), m_type(0), m_valuePtr(0) {}

    const char*          m_name;
    const hkDataClass*   m_owner;
    hkTypeManager::Type* m_type;
    const void*          m_valuePtr;
};

template void hkArrayBase<hkDataClass_MemberInfo>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkDataClass_MemberInfo_setSize

// @f4 0x1417f2980  Havok/common/base/container/pointermap/hkMap.cxx:56
void hkMapBase_hkDataObject_Handle_int_HandleOps_clear(int64_t *self)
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
      index = index + 0x18;
    } while (value3 != 0);
  }
  *(uint32_t *)(self + 1) = *(uint32_t *)(self + 1) & 0x80000000;
  return;
}

// @f4 0x1417f29b0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkDataClass_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f29b0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkDataClass_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417f2a10  Havok/common/base/container/pointermap/hkMap.cxx:67
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_clearAndDeallocate {
struct Object;
struct Entry;

struct Object
{
    uint64_t unknown000;
    uint32_t unknown008;
    int unknown00c;
};

struct Entry
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(uint64_t, int);
};

void hkMapBase_hkDataObject_Handle_int_HandleOps_clear();

void hkMapBase_hkDataObject_Handle_int_HandleOps_clearAndDeallocate(Object* object, Entry* alloc)
{
    hkMapBase_hkDataObject_Handle_int_HandleOps_clear();
    if ((object->unknown008 & 0x80000000) == 0)
    {
        alloc->unknown010(object->unknown000, (object->unknown00c + 1) * 0x18);
    }
    object->unknown00c = 0xffffffff;
    object->unknown000 = 0;
    object->unknown008 = 0;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_clearAndDeallocate

// @f4 0x1417f2aa0  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_expandOne {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1417f2aa0 (the real name: class hkDataObject & hkArray<class hkDataObject,struct hkContainerHeapAllocator>::expandOne(void)); 0x1414d7200 (hkArrayUtil::_reserveMore)


// src: Havok 2014.1.0 SDK, Common/Serialize/Data/hkDataObject.h and hkDataObject.inl (the null constructor)
class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}

    hkDataObjectImpl* m_impl;
};

class hkMemoryAllocator;

namespace hkTrait
{
    struct TypeIsClass
    {
    };
}

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);

    template <typename T>
    static void construct(T* t, int n, hkTrait::TypeIsClass)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T;
        }
    }
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    T& _expandOne(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
    if (m_size == getCapacity())
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
    }
    hkArrayUtil::construct(m_data + m_size, 1, hkTrait::TypeIsClass());
    return m_data[m_size++];
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    T& expandOne();
};

// hkArray<T, Allocator>::expandOne (src: PC_PDB_2019 0x1417f2aa0); f4check binds no target at this address under the map's name, so the function keeps its placeholder.
template <typename T, typename Allocator>
T& hkArray<T, Allocator>::expandOne()
{
    return hkArrayBase<T>::_expandOne(AllocatorType().get(this));
}

template hkDataObject& hkArray<hkDataObject, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_expandOne

// @f4 0x1417f2b60  Havok/common/base/container/pointermap/hkMap.h:248
namespace ns_hkMap_findOrInsertKey_int_HandleOps {

// The shared object the map inserts through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

extern MapGlobal hkContainerHeapAllocator_s_alloc;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    void hkMapBase_hkDataObject_Handle_int_HandleOps_findOrInsertKey(MapGlobal& global, hkDataObject_Handle key, int value);
};

// A map of one key type.
class Map : public MapBase
{
public:
    void hkMap_findOrInsertKey_int_HandleOps(hkDataObject_Handle key, int value);
};

// src: PC_PDB_2019 0x1417f2b60

// src: PC_PDB_2019 0x1417f2b60
void Map::hkMap_findOrInsertKey_int_HandleOps(hkDataObject_Handle key, int def)
{
    hkMapBase_hkDataObject_Handle_int_HandleOps_findOrInsertKey(hkContainerHeapAllocator_s_alloc, key, def);
}
}   // namespace ns_hkMap_findOrInsertKey_int_HandleOps

// @f4 0x1417f2b90  Havok/common/base/container/pointermap/hkMap.cxx:167
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_findOrInsertKey {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;

// hkMapBase::resizeTable returns an hkResult through a hidden pointer; only its slot address is modelled here.
struct ResultSlot
{
    hkUint32 m_enum;
};

extern "C" void hkMapBase_hkDataObject_Handle_int_HandleOps_resizeTable(void* self, ResultSlot* pResult, hkMemoryAllocator& alloc, int newcap);

template<typename KEY>
struct hkMapOperations;

template<>
struct hkMapOperations<hkDataObject_Handle>
{
    static hkUint32 hash(const hkDataObject_Handle& key, hkUint32 mod)
    {
        return hkUint32(hkUlong(key.p0) >> 4) * 2654435761U & mod;
    }

    static void invalidate(hkDataObject_Handle& key)
    {
        key.p0 = reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 isValid(const hkDataObject_Handle& key)
    {
        return key.p0 != reinterpret_cast<void*>(hkUlong(-1));
    }

    static hkBool32 equal(const hkDataObject_Handle& key0, const hkDataObject_Handle& key1)
    {
        return key0.p0 == key1.p0 && key0.p1 == key1.p1;
    }
};

// hkMapBase<KEY, VAL, OPS> (the shared header's type, spelled with a unit-local name so this unit defines only
// the target).  src: Havok hkMapBase
template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class MapBase
{
public:
    struct Entry
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

public:
    // The slot of key, inserting it with value def when absent.
    // src: PC_PDB_2019 0x1417f2b90
    Iterator findOrInsertKey(hkMemoryAllocator& alloc, KEY key, VAL def)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                ResultSlot result;
                hkMapBase_hkDataObject_Handle_int_HandleOps_resizeTable(this, &result, alloc, m_hashMod + m_hashMod + 2);
            }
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

    Entry* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template MapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::Iterator
MapBase<hkDataObject_Handle, int, hkMapOperations<hkDataObject_Handle> >::findOrInsertKey(
    hkMemoryAllocator& alloc, hkDataObject_Handle key, int def);
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_findOrInsertKey

// @f4 0x1417f2c60  Havok/common/base/container/pointermap/hkMap.cxx:200
// src: PC_PDB_2019 0x1417f2c60

struct hkResult
{
    enum Enum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };

    Enum m_enum;

    __forceinline hkResult() {}
    __forceinline hkResult(Enum e) : m_enum(e) {}
    __forceinline hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

namespace
{
    struct HandleOps {};
}

extern "C" int hkMapBase_hkDataObject_Handle_int_HandleOps_findKey(const void* thiz, hkDataObject_Handle key);

template <typename Key, typename Value, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        Key key;
        Value val;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    hkResult get(Key key, Value* out) const;
};

template <typename Key, typename Value, typename Ops>
hkResult hkMapBase<Key, Value, Ops>::get(Key key, Value* out) const
{
    int it = hkMapBase_hkDataObject_Handle_int_HandleOps_findKey(this, key);
    if (it <= m_hashMod)
    {
        *out = m_elem[it].val;
        return hkResult(hkResult::HK_SUCCESS);
    }
    return hkResult(hkResult::HK_FAILURE);
}

template hkResult hkMapBase<hkDataObject_Handle, int, HandleOps>::get(hkDataObject_Handle key, int* out) const;

// @f4 0x1417f2df0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:226

struct Provider {
    virtual ~Provider() {}
    virtual hkDataObject_Handle getHandle() const;
};

extern int hkMapBase_hkDataObject_Handle_int_HandleOps_getWithDefault(void* map, hkDataObject_Handle key, int defaultValue);

int SeenObjects_getObjectId(void* map, Provider* const* provider)
{
    hkDataObject_Handle key = {};
    const hkDataObject_Handle* selected;
    if (*provider) {
        selected = &(*provider)->getHandle();
    } else {
        hkDataObject_Handle empty(key);
        selected = &empty;
    }
    return hkMapBase_hkDataObject_Handle_int_HandleOps_getWithDefault(map, *selected, -1);
}

// @f4 0x1417f2eb0  Havok/common/base/container/pointermap/hkMap.cxx:212
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_getWithDefault {
namespace
{
struct HandleOps
{
    static unsigned hash(const hkDataObject_Handle& key, unsigned mod)
    {
        return (((unsigned)((unsigned __int64)key.p0 >> 4)) * 0x9e3779b1u) & mod;
    }
    static bool isEmpty(const hkDataObject_Handle& key) { return key.p0 == (void*)-1; }
    static bool equal(const hkDataObject_Handle& a, const hkDataObject_Handle& b)
    {
        return a.p0 == b.p0 && a.p1 == b.p1;
    }
};
}

template <typename K, typename V, typename Ops>
class hkMapBase
{
public:
    struct Pair
    {
        K key;
        V value;
    };

    V getWithDefault(K key, V def) const;

    Pair* m_elem;           // 0x00
    int m_numElems;         // 0x08
    int m_hashMod;          // 0x0c
};

// src: PC_PDB_2019 0x1417f2eb0
template <>
int hkMapBase<hkDataObject_Handle, int, HandleOps>::getWithDefault(hkDataObject_Handle key, int def) const
{
    if (m_hashMod > 0)
    {
        unsigned i = HandleOps::hash(key, m_hashMod);
        while (!HandleOps::isEmpty(m_elem[i].key))
        {
            if (HandleOps::equal(m_elem[i].key, key))
                return m_elem[i].value;
            i = (i + 1) & m_hashMod;
        }
    }
    return def;
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_getWithDefault

// @f4 0x1417f2f40  Havok/common/base/container/pointermap/hkMap.h:125
namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_hasKey {
// src: PC_PDB_2019 0x1417f2f40

struct __declspec(align(16)) hkDataObject_Handle
{
    void* p0;
    void* p1;
};

extern int hkMapBase_hkDataObject_Handle_int_HandleOps_findKey(const void* self, const hkDataObject_Handle* key);

// A user copy constructor is what makes MSVC return hkBool through the caller's buffer, as the game does.
class hkBool
{
public:
    hkBool(bool b) : m_bool(b) {}
    hkBool(const hkBool& b) : m_bool(b.m_bool) {}

    unsigned char m_bool;
};

struct hkMapBase
{
    struct Pair
    {
        hkDataObject_Handle key;
        int value;
    };

    Pair* m_elem;
    int m_numElems;
    int m_hashMod;

    hkBool hasKey(hkDataObject_Handle key) const;
};

hkBool hkMapBase::hasKey(hkDataObject_Handle key) const
{
    hkDataObject_Handle kKey;
    memcpy(&kKey, &key, sizeof(kKey));
    return hkBool(hkMapBase_hkDataObject_Handle_int_HandleOps_findKey(this, &kKey) <= m_hashMod);
}
}   // namespace ns_hkMapBase_hkDataObject_Handle_int_HandleOps_hasKey

// @f4 0x1417f2f90  Havok/common/base/container/pointermap/hkMap.cxx:39
// src: PC_PDB_2019 0x1417f2f90
// Initializes an hkMapBase<hkDataObject_Handle, int, HandleOps> buffer and marks all keys invalid (-1).

struct HandleMapPair
{
    uint64_t key0;
    uint64_t key1;
    int value;
    int pad14;
};

struct HandleMap
{
    HandleMapPair* m_elem;
    int m_numElems;
    int m_hashMod;

    void hkMapBase_hkDataObject_Handle_int_HandleOps_init(void* ptr, int sizeInBytes);
};

void HandleMap::hkMapBase_hkDataObject_Handle_int_HandleOps_init(void* ptr, int sizeInBytes)
{
    int maxElems = static_cast<int>(static_cast<unsigned int>(sizeInBytes) / sizeof(HandleMapPair));
    m_numElems = static_cast<int>(0x80000000u);
    m_elem = static_cast<HandleMapPair*>(ptr);
    m_hashMod = maxElems - 1;
    for (int i = 0; i < maxElems; ++i)
    {
        m_elem[i].key0 = static_cast<uint64_t>(-1);
    }
}

// @f4 0x1417f2ff0  Havok/common/base/container/pointermap/hkMap.h:237
namespace ns_hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_insert {

// The shared object the map inserts through (the shared symbols do not name it).
class MapGlobal
{
public:
    unsigned char Data[8];
};

extern MapGlobal hkContainerHeapAllocator_s_alloc;

// The storage every map type shares; the insert does the actual work.
class MapBase
{
public:
    void hkMapBase_hkDataObject_Handle_int_HandleOps_insert(MapGlobal& global, hkDataObject_Handle key, int value);
};

// A map of one key type.
class Map : public MapBase
{
public:
    void hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_insert(hkDataObject_Handle key, int value);
};

// src: PC_PDB_2019 0x1417f2ff0

// src: PC_PDB_2019 0x1417f2ff0
void Map::hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_insert(hkDataObject_Handle key, int val)
{
    hkMapBase_hkDataObject_Handle_int_HandleOps_insert(hkContainerHeapAllocator_s_alloc, key, val);
}
}   // namespace ns_hkMap_hkDataObject_Handle_int_HandleOps_hkContainerHeapAllocator_insert

// @f4 0x1417f0ce0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:85
namespace ns_nameFromType {
extern char lambda_1472f570_operator_call_helper[];

int hkTypeManager_Type_getTupleSize();

struct HavokTypeInfo
{
    int m_type;
    unsigned char pad04[4];
    HavokTypeInfo* m_target;
};

namespace
{

// src: PC_PDB_2019 0x1417f0ce0
const char* nameFromType(const HavokTypeInfo& type)
{
    switch (type.m_type)
    {
    case 1:
        return "void";
    case 2:
        return "byte";
    case 4:
        return "int";
    case 3:
        return "real";
    case 5:
        return "string";
    case 7:
        return "ref";
    case 6:
        return "struct";
    case 9:
        if (type.m_target->m_type != 3)
            return nullptr;
        switch (hkTypeManager_Type_getTupleSize())
        {
        case 4:
            return "vec4";
        case 8:
            return "vec8";
        case 12:
            return "vec12";
        case 16:
            return "vec16";
        default:
            return nullptr;
        }
    default:
        return nullptr;
    }
}

}
}   // namespace ns_nameFromType

// @f4 0x1417f0de0  Havok/common/serialize/tagfile/xml/hkXmlTagfileWriter.cpp:117
namespace ns_calcWrapMod {
// src: PC_PDB_2019 0x1417f0de0

namespace
{
    // The member types the XML tagfile writer can be handed.
    enum TagfileType
    {
        TYPE_BOOL = 1,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_INT16,
        TYPE_INT32,
        TYPE_INT64,
        TYPE_REAL
    };

    // How many values of a type fit on one line before the writer wraps.
    int calcWrapMod(const TagfileType& type)
    {
        switch (type)
        {
        case TYPE_BOOL:
            return 32;
        case TYPE_CHAR:
            return 16;
        case TYPE_INT8:
            return 8;
        case TYPE_INT16:
            return 8;
        case TYPE_INT32:
            return 1;
        case TYPE_INT64:
            return -1;
        case TYPE_REAL:
            return 1;
        }

        return 1;
    }
}
}   // namespace ns_calcWrapMod
