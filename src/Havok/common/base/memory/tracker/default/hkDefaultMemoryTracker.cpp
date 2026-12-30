// Functions of Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <math.h>
#include <string.h>
#include "shared/hkDefaultMemoryTrackerAllocator.h"
#include "shared/hkStringMapOperations.h"
#include "fields/hkDefaultMemoryTracker.h"

// @f4 0x141ac3630  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:44
namespace ns_hkDefaultMemoryTracker_ClassAlloc_operator_eq {
struct hkBool
{
    char m_bool;
};

struct hkDefaultMemoryTracker
{
    struct ClassAlloc
    {
        const char* m_typeName;
        uint64_t m_size;
        void* m_ptr;
        int m_flags;

        hkBool operator==(const ClassAlloc& rhs) const;
    };
};

int hkString_strCmp(const char* a, const char* b);

// src: PC_PDB_2019 0x141ac3630
hkBool hkDefaultMemoryTracker::ClassAlloc::operator==(const ClassAlloc& rhs) const
{
    hkBool result;
    if (m_typeName != rhs.m_typeName)
    {
        if (!m_typeName || !rhs.m_typeName || hkString_strCmp(m_typeName, rhs.m_typeName) != 0)
        {
            result.m_bool = 0;
            return result;
        }
    }
    char equal;
    if (m_size == rhs.m_size && m_ptr == rhs.m_ptr && m_flags == rhs.m_flags)
        equal = 1;
    else
        equal = 0;
    result.m_bool = equal;
    return result;
}
}   // namespace ns_hkDefaultMemoryTracker_ClassAlloc_operator_eq

// @f4 0x141ac36c0  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:239
namespace ns_hkDefaultMemoryTracker_onNewReferencedObject {
// src: PC_PDB_2019 0x141ac36c0
// hkDefaultMemoryTracker::onNewObject

class hkDefaultMemoryTracker
{
public:
    struct ClassAlloc;

    virtual void reservedSlot();
    virtual void onNewObject(const char* typeName, unsigned __int64 size, void* ptr);

protected:
    ClassAlloc* _addClassAlloc(const char* typeName, unsigned __int64 size, void* ptr, int state);
};

void hkDefaultMemoryTracker::onNewObject(const char* typeName, unsigned __int64 size, void* ptr)
{
    _addClassAlloc(typeName, size, ptr, 1);
}
}   // namespace ns_hkDefaultMemoryTracker_onNewReferencedObject

// @f4 0x141ac36e0  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:244
namespace ns_hkDefaultMemoryTracker_onDeleteReferencedObject {
void hkDefaultMemoryTracker_removeClassAlloc();

void hkDefaultMemoryTracker_onDeleteReferencedObject(void)
{
    hkDefaultMemoryTracker_removeClassAlloc();
    return;
}
}   // namespace ns_hkDefaultMemoryTracker_onDeleteReferencedObject

// @f4 0x141ac36f0  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:250
void* hkDefaultMemoryTracker_addClassAlloc(void* pThis, const char* name, unsigned __int64 size, void* ptr, int flag);

void hkDefaultMemoryTracker_onNewObject(void* pThis, const char* name, unsigned __int64 size, void* ptr)
{
    hkDefaultMemoryTracker_addClassAlloc(pThis, name, size, ptr, 0);
}

// @f4 0x141ac3710  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:255
namespace ns_hkDefaultMemoryTracker_onDeleteObject {
void hkDefaultMemoryTracker_removeClassAlloc();

void hkDefaultMemoryTracker_onDeleteObject(void)
{
    hkDefaultMemoryTracker_removeClassAlloc();
    return;
}
}   // namespace ns_hkDefaultMemoryTracker_onDeleteObject

// @f4 0x141ac3720  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:260
namespace ns_hkDefaultMemoryTracker_onNewRaw {
// Memory tracker the engine reports allocations to.
class hkDefaultMemoryTracker
{
public:
    struct ClassAlloc;

    virtual void onNewRaw(const char* name, unsigned __int64 size, void* ptr);

protected:
    ClassAlloc* _addClassAlloc(const char* name, unsigned __int64 size, void* ptr, int alignment);
};

// src: PC_PDB_2019 0x141ac3720
void hkDefaultMemoryTracker::onNewRaw(const char* name, unsigned __int64 size, void* ptr)
{
    _addClassAlloc(name, size, ptr, 0);
}
}   // namespace ns_hkDefaultMemoryTracker_onNewRaw

// @f4 0x141ac3740  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:265
void hkDefaultMemoryTracker_removeClassAlloc();

void hkDefaultMemoryTracker_onDeleteRaw(void)
{
    hkDefaultMemoryTracker_removeClassAlloc();
    return;
}

// @f4 0x141ac37c0  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:283
namespace ns_hkDefaultMemoryTracker_clearTypeDefinitions {

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
void hkCachedHashMap_ctor(void* map, hkStringMapOperations operations);
void hkCachedHashMap_dtor(void* map);
void hkCachedHashMap_swap(void* first, void* second);

// src: PC_PDB_2019 0x141ac37c0
class hkDefaultMemoryTracker
{
public:
    virtual void clearTypeDefinitions();

private:
    uint8_t trackerState[0xa8];
    uint8_t typeDefinitions[0x20];
    uint8_t criticalSection[0x28];
};

void hkDefaultMemoryTracker::clearTypeDefinitions()
{
    EnterCriticalSection(criticalSection);
    {
        uint8_t emptyMap[32];
        hkCachedHashMap_ctor(emptyMap, hkStringMapOperations());
        hkCachedHashMap_swap(typeDefinitions, emptyMap);
        hkCachedHashMap_dtor(emptyMap);
    }
    LeaveCriticalSection(criticalSection);
}
}   // namespace ns_hkDefaultMemoryTracker_clearTypeDefinitions

// @f4 0x141ac3830  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:289
namespace ns_hkDefaultMemoryTracker_findTypeDefinition {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t hkCachedHashMap_getWithDefault_hkDefaultMemoryTrackerAllocator(uint64_t, uint64_t, uint64_t);

uint64_t hkDefaultMemoryTracker_findTypeDefinition(int64_t self,uint64_t typeName)
{
  uint64_t hkDefaultMemoryTrackerAllocator;

  EnterCriticalSection((void *)(self + 0xd0));
  hkDefaultMemoryTrackerAllocator = hkCachedHashMap_getWithDefault_hkDefaultMemoryTrackerAllocator((uint64_t)(self + 0xb0), (uint64_t)(typeName), (uint64_t)(0));
  LeaveCriticalSection((void *)(self + 0xd0));
  return hkDefaultMemoryTrackerAllocator;
}
}   // namespace ns_hkDefaultMemoryTracker_findTypeDefinition

// @f4 0x141ac3890  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:295
namespace ns_hkDefaultMemoryTracker_getTypeDefinitions {
// src: PC_PDB_2019 0x141ac3890
// hkDefaultMemoryTracker::getTypeDefinitions (Havok/Common/Base/Memory/Tracker/Default/hkDefaultMemoryTracker.cpp):
// copies every registered type definition into the caller's array (when given) and returns how many there are.


// src: Havok (opaque iterator type of the hash maps)
class Dummy;


// src: Havok (hkCachedHashMap)
template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    Iterator getIterator() const;
    Iterator getNext(Iterator it) const;
    hkBool isValid(Iterator it) const;
    int getSize() const { return m_numElems; }

    void* m_elem;        // 00
    int m_numElems;      // 08
    int m_hashMod;       // 0c
};

typedef hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator> hkCachedStringHashMap;

// hkCachedHashMap<hkStringMapOperations,hkDefaultMemoryTrackerAllocator>::getValue (not bound yet)
unsigned __int64 hkCachedHashMap_getValue(const hkCachedStringHashMap* map, hkCachedStringHashMap::Iterator it);

// src: Havok (hkStringMap)
template <class V, class Allocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const { return m_map.getIterator(); }
    Iterator getNext(Iterator it) const { return m_map.getNext(it); }
    hkBool isValid(Iterator it) const { return m_map.isValid(it); }
    V getValue(Iterator it) const { return (V)hkCachedHashMap_getValue(&m_map, it); }
    int getSize() const { return m_map.getSize(); }

    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: Havok (hkMemoryTracker)
class hkMemoryTracker
{
public:
    // src: PC_PDB_2019
    struct TypeDefinition
    {
        const char* m_typeName;      // 00
        const char* m_library;       // 08
        unsigned short m_size;       // 10
        unsigned char m_alignment;   // 12
        unsigned char m_type;        // 13
    };
};

// src: PC_PDB_2019 (reduced to the fields used here)
class hkDefaultMemoryTracker : public hkMemoryTracker
{
public:
    virtual unsigned __int64 getTypeDefinitions(const TypeDefinition** typeDefinitions);

    char m_trackerData[0xb0 - 0x08];                                                    // 08 maps and free list
    hkStringMap<const TypeDefinition*, hkDefaultMemoryTrackerAllocator> m_nameTypeMap;  // b0
};

unsigned __int64 hkDefaultMemoryTracker::getTypeDefinitions(const TypeDefinition** typeDefinitions)
{
    if (typeDefinitions)
    {
        hkStringMap<const TypeDefinition*, hkDefaultMemoryTrackerAllocator>::Iterator iter = m_nameTypeMap.getIterator();
        for (; m_nameTypeMap.isValid(iter); iter = m_nameTypeMap.getNext(iter))
        {
            *typeDefinitions++ = m_nameTypeMap.getValue(iter);
        }
    }
    return m_nameTypeMap.getSize();
}
}   // namespace ns_hkDefaultMemoryTracker_getTypeDefinitions

// @f4 0x141ac3960  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:215
namespace ns_hkDefaultMemoryTracker_findClassAlloc {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern uint64_t hkMapBase_getWithDefault_uint64(uint64_t, uint64_t, uint64_t);

uint64_t hkDefaultMemoryTracker_findClassAlloc(int64_t self,uint64_t ptr)
{
  uint64_t uint;

  EnterCriticalSection((void *)(self + 0xd0));
  uint = hkMapBase_getWithDefault_uint64((uint64_t)(self + 0xa0), (uint64_t)(ptr), (uint64_t)(0));
  LeaveCriticalSection((void *)(self + 0xd0));
  return uint;
}
}   // namespace ns_hkDefaultMemoryTracker_findClassAlloc

// @f4 0x141ac39c0  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:225
namespace ns_hkDefaultMemoryTracker_setAssertRemoveAlloc {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

void hkDefaultMemoryTracker_setAssertRemoveAlloc(int64_t self,uint64_t alloc)
{
  EnterCriticalSection((void *)(self + 0xd0));
  *(uint64_t *)&((fields::hkDefaultMemoryTracker *)self)->m_assertOnRemove = alloc;
                     LeaveCriticalSection((void *)(self + 0xd0));
  return;
}
}   // namespace ns_hkDefaultMemoryTracker_setAssertRemoveAlloc

// @f4 0x141ac3a10  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:209
namespace ns_hkDefaultMemoryTracker_clearTrackingHistory {
struct hkDefaultMemoryTracker;

struct hkDefaultMemoryTracker
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
    void clearTrackingHistory();
};

void hkMapBase_clear_uint64(void*);

void hkDefaultMemoryTracker::clearTrackingHistory()
{
    hkMapBase_clear_uint64(&m10);
    hkMapBase_clear_uint64(&m20);
}
}   // namespace ns_hkDefaultMemoryTracker_clearTrackingHistory

// @f4 0x141ac3b20  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:102
namespace ns_hkDefaultMemoryTracker_addClassAlloc {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

extern hkMemoryAllocator* hkDefaultMemoryTrackerAllocator_s_allocator;

typedef hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > hkPointerMapBase;

struct Element { Element* next; };

class hkFreeList {
public:
    Element* m_free;
    unsigned __int64 m_elementSize;
    char pad10[0x30];
    char* m_top;
    char* m_blockEnd;
    char pad58[0x18];
    unsigned __int64 m_numFreeElements;
protected:
    void* addSpace();
public:
    void* allocate()
    {
        Element* p = m_free;
        if (p)
        {
            --m_numFreeElements;
            m_free = p->next;
            return p;
        }
        char* top = m_top;
        if (top >= m_blockEnd)
            return addSpace();
        --m_numFreeElements;
        m_top = top + m_elementSize;
        return top;
    }
};

class hkMemoryTracker { public: virtual ~hkMemoryTracker(); };

class hkDefaultMemoryTracker : public hkMemoryTracker {
public:
    struct ClassAlloc {
        const char* m_typeName;
        unsigned __int64 m_size;
        void* m_ptr;
        int m_flags;
    };
protected:
    ClassAlloc* _addClassAlloc(const char* typeName, unsigned __int64 size, void* ptr, int flags);
public:
    bool m_trackingEnabled;
    char pad10[0x10];
    hkPointerMapBase m_createdMap;
    hkFreeList m_classAllocFreeList;
    hkPointerMapBase m_classAllocMap;
    char pad_b0[0x20];
    char m_criticalSection[0x28];
};

// src: PC_PDB_2019 0x141ac3b20
hkDefaultMemoryTracker::ClassAlloc* hkDefaultMemoryTracker::_addClassAlloc(const char* typeName, unsigned __int64 size, void* ptr, int flags)
{
    if (!ptr)
        return 0;
    EnterCriticalSection(m_criticalSection);
    ClassAlloc* alloc = (ClassAlloc*)m_classAllocFreeList.allocate();
    alloc->m_typeName = typeName;
    alloc->m_size = size;
    alloc->m_ptr = ptr;
    alloc->m_flags = flags;
    m_classAllocMap.insert(*hkDefaultMemoryTrackerAllocator_s_allocator, (unsigned __int64)ptr, (unsigned __int64)alloc);
    if (m_trackingEnabled)
        m_createdMap.insert(*hkDefaultMemoryTrackerAllocator_s_allocator, (unsigned __int64)ptr, (unsigned __int64)alloc);
    LeaveCriticalSection(m_criticalSection);
    return alloc;
}
}   // namespace ns_hkDefaultMemoryTracker_addClassAlloc

// @f4 0x141ac3c20  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:153
namespace ns_hkDefaultMemoryTracker_removeClassAlloc {
class hkDefaultMemoryTracker;
class hkDefaultMemoryTracker {
protected:
    void _removeClassAlloc(void * ptr);
};

extern uint8_t * hkDefaultMemoryTrackerAllocator_s_allocator;
uint8_t * hkMapBase_findKey_uint64(uint8_t *, uint64_t);
uint32_t hkMapBase_insert_uint64(uint8_t *, uint8_t *, uint64_t, uint64_t);
void hkMapBase_remove_uint64_Dummy(uint8_t *, uint8_t *);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

// src: PC_PDB_2019 0x141ac3c20
void hkDefaultMemoryTracker::_removeClassAlloc(void * ptr)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)ptr;
    uint64_t *v1;
    uint8_t *uint;

    if (a1 != (uint8_t *)0x0) {
        EnterCriticalSection((uint8_t *)(self + 0xd0));
        uint = hkMapBase_findKey_uint64((uint8_t *)(self + 0xa0),(uint64_t)a1);
        if ((int)uint <= *(int *)(self + 0xac)) {
            v1 = *(uint64_t **)(*(int64_t *)(self + 0xa0) + 8 + (int64_t)(int)uint * 0x10);
            *(int64_t *)(self + 0x98) = *(int64_t *)(self + 0x98) + 1;
            *v1 = *(uint64_t *)(self + 0x30);
            *(uint64_t **)(self + 0x30) = v1;
            hkMapBase_remove_uint64_Dummy((uint8_t *)(self + 0xa0),uint);
            if (v1 == *(uint64_t **)(self + 200)) {
                *(uint64_t *)(self + 200) = 0;
            }
        }
        if (self[8] != (uint8_t)0x0) {
            uint = hkMapBase_findKey_uint64((uint8_t *)(self + 0x20),(uint64_t)a1);
            if (!((int)uint > *(int *)(self + 0x2c))) {
                hkMapBase_remove_uint64_Dummy((uint8_t *)(self + 0x20),uint);
            }
            else {
                hkMapBase_insert_uint64((uint8_t *)(self + 0x10),hkDefaultMemoryTrackerAllocator_s_allocator,(uint64_t)a1,1);
            }
        }
        LeaveCriticalSection((uint8_t *)(self + 0xd0));
    }
    return;
}
}   // namespace ns_hkDefaultMemoryTracker_removeClassAlloc

// @f4 0x141ac3d80  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:34
namespace ns_hkCachedHashMap_ctor {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern int64_t * hkDefaultMemoryTrackerAllocator_s_allocator;
extern void hkString_memSet(uint64_t, uint64_t, uint64_t);

uint64_t * hkCachedHashMap_ctor(uint64_t *self)
{
  uint64_t value1;

  value1 = ((Callback2R)(*(uint64_t *)(*hkDefaultMemoryTrackerAllocator_s_allocator + 8)))((uint64_t)(hkDefaultMemoryTrackerAllocator_s_allocator), (uint64_t)(0x180));
  *self = value1;
  hkString_memSet((uint64_t)(value1), (uint64_t)(0xff), (uint64_t)(0x180));
  *(uint32_t *)(self + 1) = 0;
  *(uint32_t *)((int64_t)self + 0xc) = 0xf;
  return self;
}
}   // namespace ns_hkCachedHashMap_ctor

// @f4 0x141ac3dd0  Havok/common/base/container/pointermap/hkMap.h:215
namespace ns_hkMap_ctor_hkDefaultMemoryTrackerAllocator {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
};

extern void* hkDefaultMemoryTrackerAllocator_s_allocator;
void hkMapBase_reserve_uint64(Object*, void*, int);

void* hkMap_ctor_hkDefaultMemoryTrackerAllocator(Object* apArg1, int nelem)
{
    apArg1->mc = 0xffffffff;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    if (nelem != 0)
    {
        hkMapBase_reserve_uint64(apArg1, hkDefaultMemoryTrackerAllocator_s_allocator, nelem);
    }
    return apArg1;
}
}   // namespace ns_hkMap_ctor_hkDefaultMemoryTrackerAllocator

// @f4 0x141ac3e50  Havok/common/base/container/stringmap/hkstringmap.h:48
// src: PC_PDB_2019 0x141ac3e50


extern void hkCachedHashMap_ctor(void* self, hkStringMapOperations operations);

void* hkStringMap_ctor_hkMemoryTracker(void* self) {
    hkCachedHashMap_ctor(self, hkStringMapOperations());
    return self;
}

// @f4 0x141ac3e70  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:45
namespace ns_hkCachedHashMap_dtor {
struct Item
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Manager
{
    void** vtable;
};

extern Manager* hkDefaultMemoryTrackerAllocator_s_allocator;

void hkCachedHashMap_dtor(Item* item)
{
    Manager* manager = hkDefaultMemoryTrackerAllocator_s_allocator;
    void** vtable = manager->vtable;
    uint32_t count = item->unk0c + 1;
    uint32_t size = (count + count * 2) * 8;
    ((void (*)(Manager*, void*, uint32_t))vtable[2])(manager, item->unk00, size);
}
}   // namespace ns_hkCachedHashMap_dtor

// @f4 0x141ac3ea0  Havok/common/base/container/pointermap/hkMap.h:232
namespace ns_hkMap_dtor_hkDefaultMemoryTrackerAllocator {
extern void* hkDefaultMemoryTrackerAllocator_s_allocator;
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkMap_dtor_hkDefaultMemoryTrackerAllocator(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkDefaultMemoryTrackerAllocator_s_allocator);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkMap_dtor_hkDefaultMemoryTrackerAllocator

// @f4 0x141ac3ed0  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_void_int_hkDefaultMemoryTrackerAllocator_dtor {
extern void* hkDefaultMemoryTrackerAllocator_s_allocator;
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_void_int_hkDefaultMemoryTrackerAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkDefaultMemoryTrackerAllocator_s_allocator);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_void_int_hkDefaultMemoryTrackerAllocator_dtor

// @f4 0x141ac3f00  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_dtor_hkDefaultMemoryTracker {
extern void* hkDefaultMemoryTrackerAllocator_s_allocator;
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_dtor_hkDefaultMemoryTracker(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkDefaultMemoryTrackerAllocator_s_allocator);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_dtor_hkDefaultMemoryTracker

// @f4 0x141ac3f40
extern uint8_t hkMemoryTracker_vftable[];
extern uint64_t hkDefaultMemoryTrackerAllocator_s_allocator;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);
extern void hkMapBase_dtor_uint64(uint64_t);
extern void hkMapBase_clearAndDeallocate_uint64(uint64_t, uint64_t);
extern void hkFreeList_freeAllMemory(uint64_t);
extern void hkCachedHashMap_dtor(uint64_t);

void hkDefaultMemoryTracker_dtor(uint64_t *self)
{
  DeleteCriticalSection((void *)(self + 0x1a));
  hkCachedHashMap_dtor((uint64_t)(self + 0x16));
  hkMapBase_clearAndDeallocate_uint64((uint64_t)(self + 0x14), (uint64_t)(hkDefaultMemoryTrackerAllocator_s_allocator));
  hkMapBase_dtor_uint64((uint64_t)(self + 0x14));
  hkFreeList_freeAllMemory((uint64_t)(self + 6));
  hkMapBase_clearAndDeallocate_uint64((uint64_t)(self + 4), (uint64_t)(hkDefaultMemoryTrackerAllocator_s_allocator));
  hkMapBase_dtor_uint64((uint64_t)(self + 4));
  hkMapBase_clearAndDeallocate_uint64((uint64_t)(self + 2), (uint64_t)(hkDefaultMemoryTrackerAllocator_s_allocator));
  hkMapBase_dtor_uint64((uint64_t)(self + 2));
  *self = reinterpret_cast<uint64_t>(hkMemoryTracker_vftable);
  return;
}

// @f4 0x141ac3fe0  Havok/common/base/container/stringmap/hkCachedHashMap.h:18
namespace ns_hkCachedHashMap_operator_new_hkDefaultMemoryTrackerAllocator {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkCachedHashMap_operator_new_hkDefaultMemoryTrackerAllocator(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x18));
  return;
}
}   // namespace ns_hkCachedHashMap_operator_new_hkDefaultMemoryTrackerAllocator

// @f4 0x141ac4030  Havok/common/base/container/stringmap/hkCachedHashMap.h:18
namespace ns_hkCachedHashMap_operator_delete_hkDefaultMemoryTrackerAllocator {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);



extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;


void hkCachedHashMap_operator_delete_hkDefaultMemoryTrackerAllocator(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkCachedHashMap_operator_delete_hkDefaultMemoryTrackerAllocator

// @f4 0x141ac4080  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:52
namespace ns_hkCachedHashMap_operator_assign_hkDefaultMemoryTrackerAllocator {

extern hkMemoryAllocator* hkDefaultMemoryTrackerAllocator_s_allocator;

namespace hkString
{
    void memCpy(void* dst, const void* src, int n);
}


template <class Ops, class Allocator>
class hkCachedHashMap
{
public:
    struct Elem
    {
        char data[24];
    };

    hkCachedHashMap& operator=(const hkCachedHashMap* other);

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Ops m_ops;
};

// src: PC_PDB_2019 0x141ac4080
template <>
hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>&
hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::operator=(const hkCachedHashMap* other)
{
    hkMemoryAllocator& allocator = *hkDefaultMemoryTrackerAllocator_s_allocator;
    allocator.blockFree(m_elem, (m_hashMod + 1) * (int)sizeof(Elem));
    m_hashMod = other->m_hashMod;
    m_numElems = other->m_numElems;
    m_elem = (Elem*)allocator.blockAlloc((m_hashMod + 1) * (int)sizeof(Elem));
    hkString::memCpy(m_elem, other->m_elem, (m_hashMod + 1) * (int)sizeof(Elem));
    return *this;
}
}   // namespace ns_hkCachedHashMap_operator_assign_hkDefaultMemoryTrackerAllocator

// @f4 0x141ac4110
namespace ns_hkDefaultMemoryTracker_scalar_deleting_dtor {
void hkDefaultMemoryTracker_dtor(void*);

void* hkDefaultMemoryTracker_scalar_deleting_dtor(void* apArg1)
{
    hkDefaultMemoryTracker_dtor(apArg1);
    return apArg1;
}
}   // namespace ns_hkDefaultMemoryTracker_scalar_deleting_dtor

// @f4 0x141ac41c0  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:167
namespace ns_hkCachedHashMap_findKey {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;


namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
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

// An unnamed memset wrapper (count passed as 32 bits).
void hkString_memSet(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

    // The slot holding key, or the end iterator (capacity) when absent.
    // src: PC_PDB_2019 0x141ac41c0
    Iterator findKey(hkUlong key) const
    {
        hkUlong hash = m_ops.hash(key);
        for (hkUlong i = hash & m_hashMod; m_elem[i].hash != hkUlong(-1); i = (i + 1) & m_hashMod)
        {
            if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key))
            {
                return reinterpret_cast<Iterator>(i);
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(m_hashMod + 1));
    }


    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};


template Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::findKey(hkUlong key) const;
}   // namespace ns_hkCachedHashMap_findKey

// @f4 0x141ac42a0  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:183
namespace ns_hkCachedHashMap_findOrInsertKey_hkDefaultMemoryTrackerAllocator {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

struct hkDefaultMemoryTrackerAllocator;

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    // The slot of key, inserting it with value when absent.
    // src: PC_PDB_2019 0x141ac42a0
    Iterator findOrInsertKey(hkUlong key, hkUlong value)
    {
        if ((m_numElems + m_numElems) > m_hashMod)
        {
            resizeTable(m_hashMod + m_hashMod + 2);
        }

        hkUlong hash = m_ops.hash(key);
        hkUlong i;
        for (i = hash & m_hashMod; true; i = (i + 1) & m_hashMod)
        {
            if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key))
            {
                return reinterpret_cast<Iterator>(i);
            }
            else if (m_elem[i].hash == hkUlong(-1))
            {
                break;
            }
        }

        m_elem[i].hash = hash;
        m_elem[i].key = key;
        m_elem[i].value = value;
        m_numElems += 1;
        return reinterpret_cast<Iterator>(i);
    }

protected:
    void resizeTable(int newcap);

public:
    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::findOrInsertKey(hkUlong key, hkUlong value);
}   // namespace ns_hkCachedHashMap_findOrInsertKey_hkDefaultMemoryTrackerAllocator

// @f4 0x141ac43a0  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:213
namespace ns_hkCachedHashMap_get {
typedef uint64_t hkUlong;






template <typename Operations, typename Allocator>
class hkCachedHashMap {
public:
    typedef class Dummy* Iterator;

    Iterator findKey(hkUlong key) const;
    hkBool isValid(Iterator it) const;
    hkUlong hkCachedHashMap_getValue(Iterator it) const;

    hkResult get(hkUlong key, hkUlong* out) const;

    struct Elem;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// src: PC_PDB_2019 0x141ac43a0
template <typename Operations, typename Allocator>
hkResult hkCachedHashMap<Operations, Allocator>::get(hkUlong key, hkUlong* out) const
{
    Iterator it = findKey(key);
    if (isValid(it)) {
        *out = hkCachedHashMap_getValue(it);
        return HK_SUCCESS;
    }
    return HK_FAILURE;
}

template hkResult hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::get(hkUlong key, hkUlong* out) const;
}   // namespace ns_hkCachedHashMap_get

// @f4 0x141ac4440  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.h:86
namespace ns_hkDefaultMemoryTracker_getClassType {
extern unsigned char hkDefaultMemoryTrackerClass[];

void* hkDefaultMemoryTracker_getClassType()
{
    return hkDefaultMemoryTrackerClass;
}
}   // namespace ns_hkDefaultMemoryTracker_getClassType

// @f4 0x141ac4450  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:70
namespace ns_hkCachedHashMap_getIterator_hkDefaultMemoryTrackerAllocator {


class Dummy
{
    char m_unused;
};

template <class OPS, class ALLOC>
class hkCachedHashMap
{
public:
    struct Elem
    {
        long long m_key;
        char m_pad[16];
    };

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;

    Dummy* getIterator() const;
};

// src: PC_PDB_2019 0x141ac4450
Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::getIterator() const
{
    int result = 0;
    long long counter = result;
    if (counter <= m_hashMod)
    {
        Elem* elem = m_elem;
        do
        {
            if (elem->m_key != -1)
            {
                break;
            }
            ++counter;
            ++result;
            elem = (Elem*)((char*)elem + sizeof(Elem));
        } while (counter <= m_hashMod);
    }
    return (Dummy*)(__int64)result;
}
}   // namespace ns_hkCachedHashMap_getIterator_hkDefaultMemoryTrackerAllocator

// @f4 0x141ac4480  Havok/common/base/container/stringmap/hkstringmap.h:130
void hkCachedHashMap_getIterator_hkDefaultMemoryTrackerAllocator();

void hkStringMap_getIterator_hkMemoryTracker(void)
{
    hkCachedHashMap_getIterator_hkDefaultMemoryTrackerAllocator();
    return;
}

// @f4 0x141ac4490  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:84
namespace ns_hkCachedHashMap_getKey {
template <class Ops, class Allocator>
class hkCachedHashMap {
public:
    struct Dummy;
    struct Elem { size_t hash; size_t key; size_t value; };
    size_t getKey(Dummy* it) const;
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
};
typedef hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator> TrackerStrMap;

// src: PC_PDB_2019 0x141ac4490
template <>
size_t TrackerStrMap::getKey(Dummy* it) const {
    int i = static_cast<int>(reinterpret_cast<size_t>(it));
    return m_elem[i].key;
}
}   // namespace ns_hkCachedHashMap_getKey

// @f4 0x141ac44a0  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:108
namespace ns_hkCachedHashMap_getNext {
typedef size_t hkUlong;

class Dummy;


template <typename OPS, typename Allocator>
class hkCachedHashMap {
public:
    typedef Dummy* Iterator;

    struct Elem {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    Iterator getNext(Iterator it) const {
        int i = static_cast<int>(reinterpret_cast<hkUlong>(it));
        for (i += 1; i <= m_hashMod; ++i) {
            if (m_elem[i].hash != hkUlong(-1)) {
                break;
            }
        }
        return reinterpret_cast<Iterator>(hkUlong(i));
    }

    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;
};

// src: PC_PDB_2019 0x141ac44a0
template Dummy* hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::getNext(Dummy* it) const;
}   // namespace ns_hkCachedHashMap_getNext

// @f4 0x141ac44e0  Havok/common/base/container/stringmap/hkstringmap.h:155
void hkCachedHashMap_getNext();

void hkStringMap_getNext(void)
{
    hkCachedHashMap_getNext();
    return;
}

// @f4 0x141ac44f0  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:225
namespace ns_hkCachedHashMap_getOrInsert_hkDefaultMemoryTrackerAllocator {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0;
};

struct Object2
{
    uint64_t m0;
};

void* hkCachedHashMap_findKey(void*, uint64_t);
Object* hkCachedHashMap_isValid(void*, void*, void*);
uint64_t hkCachedHashMap_getValue(void*, void*);
void hkCachedHashMap_insert(void*, uint64_t, uint64_t);

uint64_t hkCachedHashMap_getOrInsert_hkDefaultMemoryTrackerAllocator(void* apArg1, uint64_t key, uint64_t ifNotFound)
{
    void* tmp;
    void* result = hkCachedHashMap_findKey(apArg1, key);
    Object* result2 = hkCachedHashMap_isValid(apArg1, &tmp, result);
    if (result2->m0 != 0)
    {
        return hkCachedHashMap_getValue(apArg1, result);
    }
    hkCachedHashMap_insert(apArg1, key, ifNotFound);
    return ifNotFound;
}
}   // namespace ns_hkCachedHashMap_getOrInsert_hkDefaultMemoryTrackerAllocator

// @f4 0x141ac4580  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:92
namespace ns_hkCachedHashMap_getValue {
uint64_t hkCachedHashMap_getValue(int64_t *self,int it)
{
  return *(uint64_t *)(*self + 0x10 + (int64_t)it * 0x18);
}
}   // namespace ns_hkCachedHashMap_getValue

// @f4 0x141ac4590  Havok/common/base/container/stringmap/hkstringmap.h:143
namespace ns_hkStringMap_getValue {
class Dummy;

class hkMemoryTracker
{
public:
    struct TypeDefinition;
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
    // getValue(Iterator): the 64-bit value stored in the entry the iterator points at.
    unsigned __int64 hkCachedHashMap_getValue(Dummy* it) const;
};

template <typename V, typename ALLOC>
class hkStringMap
{
public:
    typedef Dummy* Iterator;

    V getValue(Iterator it) const;

protected:
    hkCachedHashMap<hkStringMapOperations, ALLOC> m_map;
};

// Returns the value of the entry the iterator points at.
// src: reasoned name; sits with getIterator (0x141ac4480) and getNext (0x141ac44e0) of the same
// hkStringMap instance, which forward to hkCachedHashMap in the same way.
template <typename V, typename ALLOC>
V hkStringMap<V, ALLOC>::getValue(Iterator i) const
{
    return (V)m_map.hkCachedHashMap_getValue(i);
}

template const hkMemoryTracker::TypeDefinition*
hkStringMap<const hkMemoryTracker::TypeDefinition*, hkDefaultMemoryTrackerAllocator>::getValue(Dummy* it) const;
}   // namespace ns_hkStringMap_getValue

// @f4 0x141ac45a0  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:238
namespace ns_hkCachedHashMap_getWithDefault_hkDefaultMemoryTrackerAllocator {


template<class OPS, class ALLOC>
struct hkCachedHashMap {
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    OPS m_ops;

    hkResult get(unsigned __int64 key, unsigned __int64* value) const;
    unsigned __int64 getWithDefault(unsigned __int64 key, unsigned __int64 def) const;
};

// src: PC_PDB_2019 0x141ac45a0
template<class OPS, class ALLOC>
unsigned __int64 hkCachedHashMap<OPS, ALLOC>::getWithDefault(unsigned __int64 key, unsigned __int64 def) const {
    unsigned __int64 ret = def;
    get(key, &ret);
    return ret;
}

template unsigned __int64 hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::getWithDefault(unsigned __int64, unsigned __int64) const;
}   // namespace ns_hkCachedHashMap_getWithDefault_hkDefaultMemoryTrackerAllocator

// @f4 0x141ac45f0  Havok/common/base/container/stringmap/hkCachedHashMap.h:60
namespace ns_hkCachedHashMap_hasKey {
extern uint64_t hkCachedHashMap_findKey(uint64_t, uint64_t);
extern void hkCachedHashMap_isValid(uint64_t, uint64_t, uint64_t);

uint64_t hkCachedHashMap_hasKey(uint64_t argument1,uint64_t argument2,uint64_t key)
{
  uint64_t findKey;

  findKey = hkCachedHashMap_findKey((uint64_t)(argument1), (uint64_t)(key));
  hkCachedHashMap_isValid((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(findKey));
  return argument2;
}
}   // namespace ns_hkCachedHashMap_hasKey

// @f4 0x141ac4630  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:132
namespace ns_hkCachedHashMap_insert {
// src: PC_PDB_2019 0x141654840
namespace hkString {
    int strCmp(const char* a, const char* b);
}

// src: PC_PDB_2019 (hkStringMapOperations: string keys hashed as h = 31 * h + c)
struct hkStringMapOperations {
    unsigned __int64 hash(unsigned __int64 key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        unsigned __int64 h = 0;
        for (int i = 0; p[i] != 0; ++i) {
            h = 31 * h + p[i];
        }
        return h & 0x7fffffffffffffffULL;
    }
    bool equal(unsigned __int64 a, unsigned __int64 b) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(a), reinterpret_cast<const char*>(b)) == 0;
    }
};

// src: PC_PDB_2019 (allocator tag type)

// src: PC_PDB_2019 (hkCachedHashMap: open-addressing map that keeps each key's hash)
template <class Operations, class Allocator>
class hkCachedHashMap {
public:
    void insert(unsigned __int64 key, unsigned __int64 value);

protected:
    // src: PC_PDB_2019 0x141ac4b40 (this instantiation)
    void resizeTable(int newSize);

    struct Elem {
        unsigned __int64 hash;
        unsigned __int64 key;
        unsigned __int64 value;
    };

    Elem* m_elem;      // 00
    int m_numElems;    // 08
    int m_hashMod;     // 0C
    Operations m_ops;  // 10
};

// src: PC_PDB_2019 0x141ac4630
template <class Operations, class Allocator>
void hkCachedHashMap<Operations, Allocator>::insert(unsigned __int64 key, unsigned __int64 val)
{
    unsigned __int64 hash = m_ops.hash(key);
    if (m_numElems + m_numElems > m_hashMod) {
        resizeTable(m_hashMod + m_hashMod + 2);
    }
    unsigned __int64 i;
    for (i = hash & m_hashMod; m_elem[i].hash != static_cast<unsigned __int64>(-1); i = (i + 1) & m_hashMod) {
        if (m_elem[i].hash == hash && m_ops.equal(key, m_elem[i].key)) {
            m_elem[i].hash = hash;
            m_elem[i].key = key;
            m_elem[i].value = val;
            return;
        }
    }
    m_numElems += 1;
    m_elem[i].hash = hash;
    m_elem[i].key = key;
    m_elem[i].value = val;
}

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::insert(unsigned __int64, unsigned __int64);
}   // namespace ns_hkCachedHashMap_insert

// @f4 0x141ac47b0  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:349
namespace ns_hkCachedHashMap_isOk {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;


namespace hkString
{
    int strCmp(const char* a, const char* b);
}

struct hkStringMapOperations
{
    // Java-style string hash, kept non-negative.
    hkUlong hash(hkUlong key) const
    {
        const char* p = reinterpret_cast<const char*>(key);
        hkUlong h = 0;
        for (int i = 0; p[i] != 0; ++i)
        {
            h = 31 * h + p[i];
        }
        return h & (hkUlong(-1) >> 1);
    }

    hkBool32 equal(hkUlong key0, hkUlong key1) const
    {
        return hkString::strCmp(reinterpret_cast<const char*>(key0), reinterpret_cast<const char*>(key1)) == 0;
    }
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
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

// An unnamed memset wrapper (count passed as 32 bits).
void hkString_memSet(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

    // Checks that every entry can be found again from its hash.
    // src: PC_PDB_2019 0x141ac47b0
    hkBool isOk() const
    {
        for (int i = 0; i <= m_hashMod; ++i)
        {
            hkUlong hash = m_elem[i].hash;
            if (hash != hkUlong(-1))
            {
                hkUlong key = m_elem[i].key;
                for (hkUlong j = hash & m_hashMod; true; j = (j + 1) & m_hashMod)
                {
                    if (m_elem[j].hash == hash && m_ops.equal(key, m_elem[j].key))
                    {
                        break;
                    }
                }
            }
        }
        return true;
    }


    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};


template hkBool hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::isOk() const;
}   // namespace ns_hkCachedHashMap_isOk

// @f4 0x141ac4870  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:124
namespace ns_hkCachedHashMap_isValid {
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


Object2* hkCachedHashMap_isValid(Object* apArg1, Object2* apArg2, int it)
{
    apArg2->m0 = (it <= apArg1->mc);
    return apArg2;
}
}   // namespace ns_hkCachedHashMap_isValid

// @f4 0x141ac4880  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid_hkMemoryTracker(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x141ac48a0  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:403
namespace ns_hkCachedHashMap_merge {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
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

// An unnamed memset wrapper (count passed as 32 bits).
void hkString_memSet(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

    // Inserts every entry of other into this map.
    // src: PC_PDB_2019 0x141ac48a0
    void merge(const hkCachedHashMap& other)
    {
        const int hashMod = other.m_hashMod;
        for (int i = 0; i <= hashMod; ++i)
        {
            if (other.m_elem[i].hash != hkUlong(-1))
            {
                insert(other.m_elem[i].key, other.m_elem[i].value);
            }
        }
    }


    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};


template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::merge(const hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>& other);
}   // namespace ns_hkCachedHashMap_merge

// @f4 0x141ac4910  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:312
namespace ns_hkCachedHashMap_remove_uint64 {
struct Object;
struct Object2;

struct Object
{
    unsigned char m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
};

void* hkCachedHashMap_findKey(void*, void*, void*);
Object* hkCachedHashMap_isValid(void*, void*, void*);
void hkCachedHashMap_remove_Dummy(void*, void*);

void* hkCachedHashMap_remove_uint64(void* apArg1, Object2* apArg2, void* key)
{
    __int64 tmp;
    void* result = hkCachedHashMap_findKey(apArg1, key, key);
    Object* result2 = hkCachedHashMap_isValid(apArg1, &tmp, result);
    if (result2->m0 != 0)
    {
        hkCachedHashMap_remove_Dummy(apArg1, result);
        apArg2->m0 = 0;
        return apArg2;
    }
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace ns_hkCachedHashMap_remove_uint64

// @f4 0x141ac4990  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:246
namespace ns_hkCachedHashMap_remove_Dummy {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}



template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x141ac4990
    void remove(Iterator it)
    {
        hkUlong i = reinterpret_cast<hkUlong>(it);

        --m_numElems;
        m_elem[i].hash = hkUlong(-1);

        // find lowest free slot
        hkUlong lo = (i + m_hashMod) & m_hashMod;
        while (m_elem[lo].hash != hkUlong(-1))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUlong empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; m_elem[i].hash != hkUlong(-1); i = (i + 1) & m_hashMod)
        {
            hkUlong hash = m_elem[i].hash & m_hashMod;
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
            m_elem[empty].hash = m_elem[i].hash;
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].value = m_elem[i].value;
            m_elem[i].hash = hkUlong(-1);
            empty = i;
        }
    }

protected:
    void resizeTable(int newcap);

public:
    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::remove(Dummy* it);
}   // namespace ns_hkCachedHashMap_remove_Dummy

// @f4 0x141ac4b00  Havok/common/base/container/stringmap/hkstringmap.h:172
namespace ns_hkStringMap_reset {
// addr: 0x141ac4b00
// src: reasoned name -- map swap helper


struct hkCachedHashMap {
    uint8_t storage[0x20];
};

extern "C" {
void hkCachedHashMap_ctor(hkCachedHashMap* self, hkStringMapOperations ops);
void hkCachedHashMap_swap(hkCachedHashMap* self, hkCachedHashMap* other);
void hkCachedHashMap_dtor(hkCachedHashMap* self);
}

void hkStringMap_reset(void* object)
{
    hkCachedHashMap m_newMap;
    hkCachedHashMap_ctor(&m_newMap, hkStringMapOperations());
    hkCachedHashMap_swap(reinterpret_cast<hkCachedHashMap*>(object), &m_newMap);
    hkCachedHashMap_dtor(&m_newMap);
}
}   // namespace ns_hkStringMap_reset

// @f4 0x141ac4b40  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:324
namespace ns_hkCachedHashMap_resizeTable_hkDefaultMemoryTrackerAllocator {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;
typedef unsigned __int64 hkUlong;

class Dummy;

namespace hkString
{
    int strCmp(const char* a, const char* b);
}


class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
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

struct hkDefaultMemoryTrackerAllocator
{
    static hkMemoryAllocator& get(const void*);
};

// The memory tracker's allocator.
extern hkMemoryAllocator* hkDefaultMemoryTrackerAllocator_s_allocator;

inline hkMemoryAllocator& hkDefaultMemoryTrackerAllocator::get(const void*)
{
    return *hkDefaultMemoryTrackerAllocator_s_allocator;
}

// An unnamed memset wrapper (count passed as 32 bits).
void hkString_memSet(void* dst, int value, int count);

template<typename Operations, typename Allocator>
class hkCachedHashMap
{
public:
    typedef Dummy* Iterator;

    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };

    void insert(hkUlong key, hkUlong value);

protected:
    // Rehashes every entry into a fresh table of newcap slots.
    // src: PC_PDB_2019 0x141ac4b40
    void resizeTable(int newcap)
    {
        hkMemoryAllocator& alloc = Allocator::get(this);
        int oldcap = m_hashMod + 1;
        Elem* oldelem = m_elem;
        m_elem = static_cast<Elem*>(alloc.blockAlloc(newcap * static_cast<int>(sizeof(Elem))));
        hkString_memSet(m_elem, 0xff, newcap * static_cast<int>(sizeof(Elem)));
        m_numElems = 0;
        m_hashMod = newcap - 1;

        for (int i = 0; i < oldcap; ++i)
        {
            if (oldelem[i].hash != hkUlong(-1))
            {
                insert(oldelem[i].key, oldelem[i].value);
            }
        }

        alloc.blockFree(oldelem, oldcap * static_cast<int>(sizeof(Elem)));
    }

public:

    Elem*      m_elem;
    int        m_numElems;
    int        m_hashMod;
    Operations m_ops;
};

template void hkCachedHashMap<hkStringMapOperations, hkDefaultMemoryTrackerAllocator>::resizeTable(int newcap);
}   // namespace ns_hkCachedHashMap_resizeTable_hkDefaultMemoryTrackerAllocator

// @f4 0x141ac4c10  Havok/common/base/container/stringmap/hkCachedHashMap.cxx:389
namespace ns_hkCachedHashMap_swap {
// src: PC_PDB_2019 0x141ac4c10
struct MapPair
{
    void* elem;
    int numElems;
    int hashMod;
};

void hkCachedHashMap_swap(MapPair* self, MapPair* other)
{
    void* savedElem = self->elem;
    long long savedNum = self->numElems;
    long long savedMod = self->hashMod;

    self->elem = other->elem;
    self->numElems = other->numElems;
    self->hashMod = other->hashMod;

    other->elem = savedElem;
    other->numElems = static_cast<int>(savedNum);
    other->hashMod = static_cast<int>(savedMod);
}
}   // namespace ns_hkCachedHashMap_swap

// @f4 0x142aeb280  Havok/common/base/memory/tracker/default/hkDefaultMemoryTracker.cpp:16
namespace ns_init_hkDefaultMemoryTrackerClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkDefaultMemoryTrackerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkDefaultMemoryTrackerClass()
{
    hkClass_ctor(hkDefaultMemoryTrackerClass, "hkDefaultMemoryTracker", hkReferencedObjectClass_2, 248, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkDefaultMemoryTrackerClass
