// Functions of Havok/common/serialize/util/hkBuiltinTypeRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "shared/hkStringMapOperations.h"
#include "havok_base.h"
#include "shared/hkCachedHashMap.h"
#include "types/hkClass.h"

// @f4 0x1415054a0  Havok/common/serialize/util/hkBuiltinTypeRegistry.cpp:30
namespace ns_hkBuiltinTypeRegistry_addType {
class hkTypeInfo { public: const char* m_typeName; const char* m_scopedName; void* m_finish; void* m_cleanup; const void* m_vtable; unsigned long long m_size; };

class hkDynamicClassNameRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void getName(); virtual void getClassByName(); virtual void getClasses(); virtual void setName();
    virtual void registerClass(const hkClass* klass, const char* name);
};
class hkTypeInfoRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void addType(const hkTypeInfo* info);
};
class hkVtableClassRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void registerVtable(const void* vtable, const hkClass* klass);
};
extern hkDynamicClassNameRegistry* hkSingleton_hkDefaultClassNameRegistry_s_instance;
extern hkTypeInfoRegistry* hkSingleton_hkTypeInfoRegistry_s_instance;
extern hkVtableClassRegistry* hkSingleton_hkVtableClassRegistry_s_instance;

class hkBuiltinTypeRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void getTypeInfoRegistry(); virtual void getClassNameRegistry(); virtual void getVtableClassRegistry();
    virtual void addType(const hkTypeInfo* info, const hkClass* klass);
};

// src: PC_PDB_2019 0x1415054a0
void hkBuiltinTypeRegistry::addType(const hkTypeInfo* info, const hkClass* klass)
{
    hkDynamicClassNameRegistry* names = hkSingleton_hkDefaultClassNameRegistry_s_instance;
    names->registerClass(klass, klass->getName());
    hkSingleton_hkTypeInfoRegistry_s_instance->addType(info);
    if (klass->getNumInterfaces() > 0)
        hkSingleton_hkVtableClassRegistry_s_instance->registerVtable(info->m_vtable, klass);
}
}   // namespace ns_hkBuiltinTypeRegistry_addType

// @f4 0x1415056d0  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x1415056d0
// hkStringMap<hkClass const*, hkContainerHeapAllocator>::hkStringMap
// Starts the map empty.

class hkClass;



template <typename KEY, typename ALLOC>
class hkStringMap : public hkCachedHashMap<hkStringMapOperations, ALLOC>
{
public:
	hkStringMap();
};

template <typename KEY, typename ALLOC>
hkStringMap<KEY, ALLOC>::hkStringMap()
	: hkCachedHashMap<hkStringMapOperations, ALLOC>(hkStringMapOperations())
{
}

template class hkStringMap<hkClass const*, hkContainerHeapAllocator>;
}   // namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_ctor

// @f4 0x141505730  Havok/common/serialize/util/hkBuiltinTypeRegistry.cpp:43
namespace ns_hkDefaultBuiltinTypeRegistry_ctor {
struct hkDefaultBuiltinTypeRegistry;

struct hkDefaultBuiltinTypeRegistry
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
};

extern unsigned char hkDefaultBuiltinTypeRegistry_vftable[];
void hkDefaultBuiltinTypeRegistry_init(hkDefaultBuiltinTypeRegistry*);

void* hkDefaultBuiltinTypeRegistry_ctor(hkDefaultBuiltinTypeRegistry* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkDefaultBuiltinTypeRegistry_vftable;
    hkDefaultBuiltinTypeRegistry_init(apArg1);
    return apArg1;
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_ctor

// @f4 0x141505760  Havok/common/base/reflection/registry/hkDefaultClassNameRegistry.h:21
namespace ns_hkDefaultClassNameRegistry_ctor {
// addr: 0x141505760
// src: reasoned name -- hkDefaultClassNameRegistry constructor


struct hkCachedHashMap {
    void* impl;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(hkCachedHashMap* self, hkStringMapOperations ops);

extern void* hkDynamicClassNameRegistry_vftable[];
extern const char str_hk_2014_1_0_r1[];
extern void* hkDefaultClassNameRegistry_vftable[];

struct hkDefaultClassNameRegistry {
    void* vtable;
    uint32_t m_memSizeAndRefCount;
    const char* m_name;
    hkCachedHashMap m_map;
};

hkDefaultClassNameRegistry* hkDefaultClassNameRegistry_ctor(hkDefaultClassNameRegistry* self)
{
    self->m_memSizeAndRefCount = 0xffff0001u;
    self->vtable = hkDynamicClassNameRegistry_vftable;
    self->m_name = str_hk_2014_1_0_r1;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&self->m_map, hkStringMapOperations());
    self->vtable = hkDefaultClassNameRegistry_vftable;
    return self;
}
}   // namespace ns_hkDefaultClassNameRegistry_ctor

// @f4 0x1415057b0  Havok/common/base/reflection/registry/hkDynamicClassNameRegistry.h:23
namespace ns_hkDynamicClassNameRegistry_ctor {
extern const void* const hkDynamicClassNameRegistry_vftable[];


struct hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator
{
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator* map, hkStringMapOperations operations);

struct hkClassNameRegistry
{
    const void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint8_t pad0C[4];
};

struct hkDynamicClassNameRegistry : hkClassNameRegistry
{
    const char* m_name;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator m_map;

    // src: PC_PDB_2019 0x1415057b0
    hkDynamicClassNameRegistry(char const* name);
};

hkDynamicClassNameRegistry::hkDynamicClassNameRegistry(char const* name)
{
    m_name = name;
    vtable = hkDynamicClassNameRegistry_vftable;
    m_memSizeAndRefCount = 0xffff0001u;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(&m_map, hkStringMapOperations());
}
}   // namespace ns_hkDynamicClassNameRegistry_ctor

// @f4 0x141505820  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hkClass_hkContainerHeapAllocator_dtor {

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};


extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141505820
template <>
hkArray<const hkClass*, hkContainerHeapAllocator>::~hkArray()
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(const hkClass*)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hkClass_hkContainerHeapAllocator_dtor

// @f4 0x141505890  Havok/common/base/container/pointermap/hkpointermap.h:123
namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_dtor {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void hkPointerMap_void_hkClass_hkContainerHeapAllocator_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(apArg1);
}
}   // namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_dtor

// @f4 0x141505900
namespace ns_hkDefaultClassNameRegistry_dtor {
struct hkDefaultClassNameRegistry;

struct hkDefaultClassNameRegistry
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);

void* hkDefaultClassNameRegistry_dtor(hkDefaultClassNameRegistry* apArg1)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkDefaultClassNameRegistry_dtor

// @f4 0x141505930
namespace ns_hkDynamicClassNameRegistry_dtor {
struct hkDynamicClassNameRegistry;

struct hkDynamicClassNameRegistry
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char hkBaseObject_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*);

void* hkDynamicClassNameRegistry_dtor(hkDynamicClassNameRegistry* apArg1)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m18);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkDynamicClassNameRegistry_dtor

// @f4 0x141505970
namespace ns_hkVtableClassRegistry_dtor {
struct hkVtableClassRegistry;

struct hkVtableClassRegistry
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);

void* hkVtableClassRegistry_dtor(hkVtableClassRegistry* apArg1)
{
    hkMapBase_clearAndDeallocate_uint64(&apArg1->m10, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkVtableClassRegistry_dtor

// @f4 0x1415059b0  Havok/common/serialize/util/hkBuiltinTypeRegistry.h:24
namespace ns_hkBuiltinTypeRegistry_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkBuiltinTypeRegistry_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkBuiltinTypeRegistry_operator_new

// @f4 0x1415059e0  Havok/common/base/reflection/registry/hkDefaultClassNameRegistry.h:20
namespace ns_hkDefaultClassNameRegistry_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkDefaultClassNameRegistry_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkDefaultClassNameRegistry_operator_new

// @f4 0x141505a10  Havok/common/base/reflection/registry/hkTypeInfoRegistry.h:22
namespace ns_hkTypeInfoRegistry_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkTypeInfoRegistry_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkTypeInfoRegistry_operator_new

// @f4 0x141505a40  Havok/common/base/reflection/registry/hkVtableClassRegistry.h:23
namespace ns_hkVtableClassRegistry_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkVtableClassRegistry_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkVtableClassRegistry_operator_new

// @f4 0x141505a70  Havok/common/serialize/util/hkBuiltinTypeRegistry.h:24
namespace ns_hkBuiltinTypeRegistry_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkBuiltinTypeRegistry_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkBuiltinTypeRegistry_operator_delete

// @f4 0x141505ac0  Havok/common/base/reflection/registry/hkClassNameRegistry.h:17
namespace ns_hkClassNameRegistry_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkClassNameRegistry_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkClassNameRegistry_operator_delete

// @f4 0x141505b10  Havok/common/base/reflection/registry/hkDefaultClassNameRegistry.h:20
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDefaultClassNameRegistry_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141505b60  Havok/common/base/reflection/registry/hkDynamicClassNameRegistry.h:20
namespace ns_hkDynamicClassNameRegistry_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkDynamicClassNameRegistry_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkDynamicClassNameRegistry_operator_delete

// @f4 0x141505bb0  Havok/common/base/reflection/registry/hkVtableClassRegistry.h:23
namespace ns_hkVtableClassRegistry_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkVtableClassRegistry_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkVtableClassRegistry_operator_delete

// @f4 0x141505c10
namespace ns_hkBuiltinTypeRegistry_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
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
}   // namespace ns_hkBuiltinTypeRegistry_scalar_deleting_dtor

// @f4 0x141505c70
namespace ns_hkClassNameRegistry_scalar_deleting_dtor {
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
}   // namespace ns_hkClassNameRegistry_scalar_deleting_dtor

// @f4 0x141505cd0
namespace ns_hkDefaultBuiltinTypeRegistry_scalar_deleting_dtor {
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
}   // namespace ns_hkDefaultBuiltinTypeRegistry_scalar_deleting_dtor

// @f4 0x141505d30
namespace ns_hkDefaultClassNameRegistry_scalar_deleting_dtor {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void* self);

extern char hkBaseObject_vftable;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* ptr, uint32_t size);
};

struct TlsBlock {
    char pad00[0x58];
    hkMemoryAllocator* allocator;
};

struct hkDefaultClassNameRegistry {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
    char pad0c[0x0c];
};

hkDefaultClassNameRegistry* hkDefaultClassNameRegistry_scalar_deleting_dtor(hkDefaultClassNameRegistry* self, int flags)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor((char*)self + 0x18);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x38;
        if (self->memSize != 0xffff)
            size = self->memSize;

        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        hkMemoryAllocator* allocator = tls->allocator;
        allocator->blockFree(self, size);
    }

    return self;
}
}   // namespace ns_hkDefaultClassNameRegistry_scalar_deleting_dtor

// @f4 0x141505da0
namespace ns_hkDynamicClassNameRegistry_scalar_deleting_dtor {
struct hkDynamicClassNameRegistry;
struct Object2;
struct hkMemoryAllocator;

struct hkDynamicClassNameRegistry
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(void*, int);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkDynamicClassNameRegistry_scalar_deleting_dtor(hkDynamicClassNameRegistry* apArg1, int apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_dtor(&apArg1->m18, apArg2);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x30;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(apArg1, value);
    }
    return apArg1;
}
}   // namespace ns_hkDynamicClassNameRegistry_scalar_deleting_dtor

// @f4 0x141505e10
namespace ns_hkVtableClassRegistry_scalar_deleting_dtor {
struct hkVtableClassRegistry;
struct Object2;
struct hkMemoryAllocator;

struct hkVtableClassRegistry
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor_uint64(void*);
void hkMapBase_clearAndDeallocate_uint64(void*, void*);
extern "C" __declspec(dllimport) Object2* __stdcall TlsGetValue(int);

void* hkVtableClassRegistry_scalar_deleting_dtor(hkVtableClassRegistry* apArg1, int apArg2)
{
    hkMapBase_clearAndDeallocate_uint64(&apArg1->m10, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor_uint64(&apArg1->m10);
    apArg1->m0 = hkBaseObject_vftable;
    if ((apArg2 & 1) != 0)
    {
        int value = 0x20;
        if (apArg1->ma != 0xffff)
        {
            value = apArg1->ma;
        }
        TlsGetValue(hkMemoryRouter_s_memoryRouter)->m58->blockFree(apArg1, value);
    }
    return apArg1;
}
}   // namespace ns_hkVtableClassRegistry_scalar_deleting_dtor

// @f4 0x141505ed0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hkClass_clearAndDeallocate_hkBuiltinTypeRegistry {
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

void hkArrayBase_hkClass_clearAndDeallocate_hkBuiltinTypeRegistry(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hkClass_clearAndDeallocate_hkBuiltinTypeRegistry

// @f4 0x141505f30  Havok/common/base/container/array/hkarray.inl:361
namespace ns_hkArrayBase_hkClass_expandOne {

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};


template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141505f30
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<const hkClass*>;
}   // namespace ns_hkArrayBase_hkClass_expandOne

// @f4 0x141505f80  Havok/common/base/container/array/hkarray.inl:274
namespace ns_hkArrayBase_hkClass_pushBack {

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

class hkClass;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141505f80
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

template void hkArrayBase<const hkClass*>::_pushBack(hkMemoryAllocator& alloc, const hkClass* const& t);
}   // namespace ns_hkArrayBase_hkClass_pushBack

// @f4 0x141505fe0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hkClass_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141505fe0)


extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};


template struct hkArray<Elem>;
}   // namespace ns_hkArray_hkClass_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141506040  Havok/common/base/container/array/hkarray.h:351
namespace ns_hkArray_hkClass_hkContainerHeapAllocator_expandOne {
struct QwordArray {
    uint64_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, QwordArray* array, uint32_t itemSize);

uint64_t* hkArray_hkClass_hkContainerHeapAllocator_expandOne(QwordArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace ns_hkArray_hkClass_hkContainerHeapAllocator_expandOne

// @f4 0x1415060a0  Havok/common/base/reflection/registry/hkDynamicClassNameRegistry.h:39
namespace ns_hkDynamicClassNameRegistry_getClassByName {
struct hkDynamicClassNameRegistry;

struct hkDynamicClassNameRegistry
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(void*, void*, int);

void hkDynamicClassNameRegistry_getClassByName(hkDynamicClassNameRegistry* apArg1, void* className)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator(&apArg1->m18, className, 0);
}
}   // namespace ns_hkDynamicClassNameRegistry_getClassByName

// @f4 0x1415060b0  Havok/common/base/reflection/registry/hkVtableClassRegistry.h:41
namespace ns_hkVtableClassRegistry_getClassFromVirtualInstance {
struct Object;
struct hkVtableClassRegistry;

struct Object
{
    void* m0; // +0x0
};

struct hkVtableClassRegistry
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault_uint64(void*, void*, int);

void hkVtableClassRegistry_getClassFromVirtualInstance(hkVtableClassRegistry* apArg1, Object* obj)
{
    hkMapBase_getWithDefault_uint64(&apArg1->m10, obj->m0, 0);
}
}   // namespace ns_hkVtableClassRegistry_getClassFromVirtualInstance

// @f4 0x1415060c0  Havok/common/base/reflection/registry/hkVtableClassRegistry.h:31
namespace ns_hkVtableClassRegistry_getClassFromVtable {
struct hkVtableClassRegistry;

struct hkVtableClassRegistry
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkMapBase_getWithDefault_uint64(void*, void*, int);

void hkVtableClassRegistry_getClassFromVtable(hkVtableClassRegistry* apArg1, void* vtable)
{
    hkMapBase_getWithDefault_uint64(&apArg1->m10, vtable, 0);
}
}   // namespace ns_hkVtableClassRegistry_getClassFromVtable

// @f4 0x1415060d0  Havok/common/serialize/util/hkBuiltinTypeRegistry.cpp:61
namespace ns_hkDefaultBuiltinTypeRegistry_getClassNameRegistry {
extern void* hkSingleton_hkDefaultClassNameRegistry_s_instance;

void* hkDefaultBuiltinTypeRegistry_getClassNameRegistry()
{
    return hkSingleton_hkDefaultClassNameRegistry_s_instance;
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_getClassNameRegistry

// @f4 0x1415060e0  Havok/common/base/reflection/registry/hkDynamicClassNameRegistry.h:45
namespace ns_hkDynamicClassNameRegistry_getClasses {

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator getIterator() const;
    hkUlong getValue(Iterator i) const;
    Iterator getNext(Iterator i) const;
    hkBool isValid(Iterator i) const;

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const
    {
        return m_map.getIterator();
    }
    V getValue(Iterator i) const
    {
        return (V)m_map.getValue(i);
    }
    Iterator getNext(Iterator i) const
    {
        return m_map.getNext(i);
    }
    hkBool isValid(Iterator i) const
    {
        return m_map.isValid(i);
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual const char* getName() const = 0;
    virtual const hkClass* getClassByName(const char* className) const = 0;
    virtual void getClasses(hkArray<const hkClass*>& classes) const = 0;
};

// Havok 2014.1 hkDynamicClassNameRegistry.h
class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    virtual const char* getName() const;
    virtual const hkClass* getClassByName(const char* className) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

protected:
    const char* m_name;
    hkStringMap<const hkClass*> m_map;
};

// src: PC_PDB_2019 0x1415060e0
void hkDynamicClassNameRegistry::getClasses(hkArray<const hkClass*>& classes) const
{
    hkStringMap<const hkClass*>::Iterator iter = m_map.getIterator();
    while (m_map.isValid(iter))
    {
        classes.expandOne() = m_map.getValue(iter);
        iter = m_map.getNext(iter);
    }
}
}   // namespace ns_hkDynamicClassNameRegistry_getClasses

// @f4 0x1415061a0  Havok/common/base/reflection/registry/hkVtableClassRegistry.h:59
namespace ns_hkVtableClassRegistry_getClasses {
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* getClassFromVtable(const void* vtable);
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

protected:
    hkPointerMap<const void*, const hkClass*> m_map;
};

// Appends every registered class to classes.
// src: PC_PDB_2019 0x1415061a0
void hkVtableClassRegistry::getClasses(hkArray<const hkClass*>& classes) const
{
    hkPointerMap<const void*, const hkClass*>::Iterator iter = m_map.getIterator();
    while (m_map.isValid(iter))
    {
        classes.pushBack(m_map.getValue(iter));
        iter = m_map.getNext(iter);
    }
}
}   // namespace ns_hkVtableClassRegistry_getClasses

// @f4 0x141506330  Havok/common/base/reflection/registry/hkDynamicClassNameRegistry.h:27
uint64_t hkDynamicClassNameRegistry_getName(Scaleform_ArrayDataBase_GetCapacity_ButtonActionBase_Object *object)
{
    return object->unk10;
}

// @f4 0x141506340  Havok/common/base/container/pointermap/hkMap.h:298
namespace ns_hkMapBase_getNext {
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

int64_t hkMapBase_getNext(Container* object, int32_t it)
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
}   // namespace ns_hkMapBase_getNext

// @f4 0x141506380  Havok/common/base/container/pointermap/hkpointermap.h:269
namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getNext {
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

int64_t hkPointerMap_void_hkClass_hkContainerHeapAllocator_getNext(Container* object, int32_t i)
{
    int64_t count = object->count;
    int32_t nextIndex = i + 1;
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
}   // namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getNext

// @f4 0x1415063c0  Havok/common/base/container/stringmap/hkstringmap.h:155
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();

void hkStringMap_hkClass_hkContainerHeapAllocator_getNext(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext();
    return;
}

// @f4 0x1415063d0  Havok/common/base/container/array/hkarray.inl:41
namespace ns_hkArrayBase_hkClass_getSize {
// src: PC_PDB_2019 0x1415063d0  int hkArrayBase<hkClass const*>::getSize() const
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
}   // namespace ns_hkArrayBase_hkClass_getSize

// @f4 0x1415063e0  Havok/common/serialize/util/hkBuiltinTypeRegistry.cpp:56
namespace ns_hkDefaultBuiltinTypeRegistry_getTypeInfoRegistry {
extern void* hkSingleton_hkTypeInfoRegistry_s_instance;

void* hkDefaultBuiltinTypeRegistry_getTypeInfoRegistry()
{
    return hkSingleton_hkTypeInfoRegistry_s_instance;
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_getTypeInfoRegistry

// @f4 0x1415063f0  Havok/common/base/container/pointermap/hkMap.h:282
namespace ns_hkMapBase_getValue {
struct Table
{
    void** entries;
};

void* hkMapBase_getValue(Table* table, int it)
{
    return table->entries[it * 2 + 1];
}
}   // namespace ns_hkMapBase_getValue

// @f4 0x141506400  Havok/common/base/container/pointermap/hkpointermap.h:257
namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getValue {
struct Table
{
    void** entries;
};

void* hkPointerMap_void_hkClass_hkContainerHeapAllocator_getValue(Table* table, int i)
{
    return table->entries[i * 2 + 1];
}
}   // namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getValue

// @f4 0x141506410  Havok/common/base/container/stringmap/hkstringmap.h:143
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_hkClass_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}

// @f4 0x141506420  Havok/common/base/reflection/hkTypeInfo.h:45
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * hkTypeInfo_getVtable();
};

// hkTypeInfo_getVtable: returns the pointer stored at offset 0x20 of the object.
void * Object20::hkTypeInfo_getVtable()
{
    return this->unk20;
}

// @f4 0x141506430  Havok/common/serialize/util/hkBuiltinTypeRegistry.cpp:66
extern void* hkSingleton_hkVtableClassRegistry_s_instance;

void* hkDefaultBuiltinTypeRegistry_getVtableClassRegistry()
{
    return hkSingleton_hkVtableClassRegistry_s_instance;
}

// @f4 0x141506440  Havok/common/base/container/pointermap/hkpointermap.h:185
namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getWithDefault {
void hkMapBase_getWithDefault_uint64();

void hkPointerMap_void_hkClass_hkContainerHeapAllocator_getWithDefault(void)
{
    hkMapBase_getWithDefault_uint64();
    return;
}
}   // namespace ns_hkPointerMap_void_hkClass_hkContainerHeapAllocator_getWithDefault

// @f4 0x141506450  Havok/common/base/container/stringmap/hkstringmap.h:87
namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_getWithDefault {
void hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();

void hkStringMap_hkClass_hkContainerHeapAllocator_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault_hkContainerHeapAllocator();
    return;
}
}   // namespace ns_hkStringMap_hkClass_hkContainerHeapAllocator_getWithDefault

// @f4 0x141506460  Havok/common/serialize/util/hkBuiltinTypeRegistry.cpp:49
namespace ns_hkDefaultBuiltinTypeRegistry_init {
// src: reasoned (stand-in types)
class hkTypeInfo;
class hkClass;
class hkVtableClassRegistry {
public:
    void registerList(const hkTypeInfo* const* typeInfos, const hkClass* const* classes);
};
class hkTypeInfoRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void registerTypeInfo(); virtual void finishLoadedObject(); virtual void cleanupLoadedObject(); virtual void merge();
    virtual void getTypeInfo(); virtual void registerList();
    virtual void registerClassList(const hkClass* const* classes);  // slot 10, 0x50
};
class hkDumbRegistry {
public:
    virtual void v0(); virtual void v1(); virtual void getClassType(); virtual void deleteThisReferencedObject();
    virtual void addType(const hkTypeInfo* info);  // slot 4, 0x20
};

extern hkTypeInfoRegistry* hkSingleton_hkDefaultClassNameRegistry_s_instance;      // src: reasoned
extern hkDumbRegistry* hkSingleton_hkTypeInfoRegistry_s_instance;          // src: reasoned
extern hkVtableClassRegistry* hkSingleton_hkVtableClassRegistry_s_instance;   // src: reasoned
extern const hkClass* hkHavokCurrentClasses_hkHavokDefaultClassRegistry[];         // src: reasoned
extern const hkTypeInfo* hkBuiltinTypeRegistry_StaticLinkedTypeInfos[];      // src: reasoned
extern const hkClass* hkBuiltinTypeRegistry_StaticLinkedClasses[];         // src: reasoned

class hkBuiltinTypeRegistry {
public:
    virtual void init();
};

// src: PC_PDB_2019 0x141506460
class hkDefaultBuiltinTypeRegistry : public hkBuiltinTypeRegistry {
public:
    virtual void init();
};

void hkDefaultBuiltinTypeRegistry::init() {
    hkSingleton_hkDefaultClassNameRegistry_s_instance->registerClassList((const hkClass* const*)hkHavokCurrentClasses_hkHavokDefaultClassRegistry);
    hkDumbRegistry* reg = hkSingleton_hkTypeInfoRegistry_s_instance;
    for (const hkTypeInfo* const* p = hkBuiltinTypeRegistry_StaticLinkedTypeInfos; *p; ++p) {
        reg->addType(*p);
    }
    hkSingleton_hkVtableClassRegistry_s_instance->registerList(hkBuiltinTypeRegistry_StaticLinkedTypeInfos, hkBuiltinTypeRegistry_StaticLinkedClasses);
}
}   // namespace ns_hkDefaultBuiltinTypeRegistry_init

// @f4 0x141506580  Havok/common/base/container/stringmap/hkstringmap.h:161
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkClass_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}

// @f4 0x1415065a0  Havok/common/base/reflection/registry/hkDynamicClassNameRegistry.h:76
namespace ns_hkDynamicClassNameRegistry_merge_hkStringMap {

template <typename Operations, typename Allocator = hkContainerHeapAllocator>
class hkCachedHashMap
{
public:
    typedef class Dummy* Iterator;

    Iterator getIterator() const;
    hkUlong getValue(Iterator i) const;
    Iterator getNext(Iterator i) const;
    hkBool isValid(Iterator i) const;

protected:
    struct Elem
    {
        hkUlong hash;
        hkUlong key;
        hkUlong value;
    };
    Elem* m_elem;
    int m_numElems;
    int m_hashMod;
    Operations m_ops;
};

// Havok 2014.1 hkStringMap.h
template <typename V, typename Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    typedef typename hkCachedHashMap<hkStringMapOperations, Allocator>::Iterator Iterator;

    Iterator getIterator() const
    {
        return m_map.getIterator();
    }
    V getValue(Iterator i) const
    {
        return (V)m_map.getValue(i);
    }
    Iterator getNext(Iterator i) const
    {
        return m_map.getNext(i);
    }
    hkBool isValid(Iterator i) const
    {
        return m_map.isValid(i);
    }

protected:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// Havok 2014.1 hkClassNameRegistry.h
class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual const char* getName() const = 0;
    virtual const hkClass* getClassByName(const char* className) const = 0;
    virtual void getClasses(hkArray<const hkClass*>& classes) const = 0;
};

// Havok 2014.1 hkDynamicClassNameRegistry.h
class hkDynamicClassNameRegistry : public hkClassNameRegistry
{
public:
    virtual const char* getName() const;
    virtual void setName(const char* name);
    virtual const hkClass* getClassByName(const char* className) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;
    virtual void registerClass(const hkClass* klass, const char* name = 0);
    virtual void registerList(const hkClass* const* classes);
    virtual void merge(const hkStringMap<const hkClass*>& mergeFromMap);
    virtual void merge(const hkClassNameRegistry& mergeFrom);

protected:
    const char* m_name;
    hkStringMap<const hkClass*> m_map;
};

// src: PC_PDB_2019 0x1415065a0
void hkDynamicClassNameRegistry::merge(const hkStringMap<const hkClass*>& mergeFromMap)
{
    hkStringMap<const hkClass*>::Iterator iter = mergeFromMap.getIterator();
    while (mergeFromMap.isValid(iter))
    {
        registerClass(mergeFromMap.getValue(iter));
        iter = mergeFromMap.getNext(iter);
    }
}
}   // namespace ns_hkDynamicClassNameRegistry_merge_hkStringMap

// @f4 0x141506630  Havok/common/base/reflection/registry/hkDynamicClassNameRegistry.h:87
namespace ns_hkDynamicClassNameRegistry_merge_hkClassNameRegistry {
class Allocator;

class hkClassNameRegistry {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getName();
    virtual void getClassByName();
    virtual void getClasses(void* out);
};

class hkDynamicClassNameRegistry {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getName();
    virtual void getClassByName();
    virtual void getClasses();
    virtual void setName();
    virtual void registerClass(void* item, void* unused);
};

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t size);
};

struct PtrArray {
    void** data;
    uint32_t size;
    uint32_t capacity;
};

extern Allocator hkContainerHeapAllocator_s_alloc;

void hkDynamicClassNameRegistry_merge(hkDynamicClassNameRegistry* target, hkClassNameRegistry* mergeFrom)
{
    PtrArray classes;
    classes.data = 0;
    classes.size = 0;
    classes.capacity = 0x80000000;

    mergeFrom->getClasses(&classes);

    for (int index = 0; index < (int)classes.size; ++index) {
        void* item = classes.data[index];
        target->registerClass(item, 0);
    }

    uint32_t capacity = classes.capacity;
    classes.size = 0;
    if ((int)capacity >= 0) {
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        allocator->bufFree(classes.data, (capacity & 0x3fffffff) * 8);
    }
}
}   // namespace ns_hkDynamicClassNameRegistry_merge_hkClassNameRegistry

// @f4 0x1415066f0  Havok/common/base/container/array/hkarray.h:345
namespace ns_hkArray_hkClass_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& e)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, e);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkClass_hkContainerHeapAllocator_pushBack

// @f4 0x141506750  Havok/common/base/reflection/registry/hkDynamicClassNameRegistry.h:59
namespace ns_hkDynamicClassNameRegistry_registerClass {
class hkClass;
struct hkDynamicClassNameRegistry
{
    void* unk00;
    void* unk08;
    void* m_name;
};

void* hkClass_getName(void* self);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* self, void* arg1, void* arg2);

void hkDynamicClassNameRegistry_registerClass(hkDynamicClassNameRegistry* self, void* klass, void* name)
{
    if (name == 0)
        name = hkClass_getName(klass);

    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((char*)self + 0x18, name, klass);
}
}   // namespace ns_hkDynamicClassNameRegistry_registerClass

// @f4 0x141506790  Havok/common/base/reflection/registry/hkDynamicClassNameRegistry.h:65
namespace ns_hkDynamicClassNameRegistry_registerList {
struct Object;

struct hkDynamicClassNameRegistry
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void getName();
    virtual void getClassByName();
    virtual void getClasses();
    virtual void setName();
    virtual void registerClass(Object* entry, int flags);
};

void hkDynamicClassNameRegistry_registerList(hkDynamicClassNameRegistry* processor, Object** classes)
{
    Object** current = classes;
    Object* entry = *current;
    while (entry != 0) {
        processor->registerClass(entry, 0);
        entry = *(++current);
    }
}
}   // namespace ns_hkDynamicClassNameRegistry_registerList

// @f4 0x1415067e0  Havok/common/base/reflection/registry/hkTypeInfoRegistry.h:67
struct ItemLink
{
    void* value;
    ItemLink* next;
};

struct Receiver
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* item);
};

void hkTypeInfoRegistry_registerList(Receiver* receiver, ItemLink* item)
{
    void* value = item->value;
    while (value != 0) {
        receiver->unk20(value);
        item = (ItemLink*)((char*)item + 8);
        value = *(void**)(item + 0);
    }
}

// @f4 0x141506aa0  Havok/common/base/object/hkSingleton.h:34
namespace ns_hkSingleton_hkTypeInfoRegistry_replaceInstance {

class hkTypeInfoRegistry : public hkReferencedObject
{
};

extern hkTypeInfoRegistry* hkSingleton_hkTypeInfoRegistry_s_instance; // hkSingleton<hkTypeInfoRegistry>::s_instance

template <class T> class hkSingleton
{
public:
    static void replaceInstance(T* t)
    {
        if (hkSingleton_hkTypeInfoRegistry_s_instance)
            hkSingleton_hkTypeInfoRegistry_s_instance->removeReference();
        hkSingleton_hkTypeInfoRegistry_s_instance = t;
    }
};

template void hkSingleton<hkTypeInfoRegistry>::replaceInstance(hkTypeInfoRegistry*);
}   // namespace ns_hkSingleton_hkTypeInfoRegistry_replaceInstance

// @f4 0x141506b00  Havok/common/base/object/hkSingleton.h:34
namespace ns_hkSingleton_hkVtableClassRegistry_replaceInstance {
// src: PC_PDB_2019 0x141506b00
// Havok/Common/Serialize/Util/hkBuiltinTypeRegistry.cpp: swaps the vtable class registry singleton, dropping
// the reference the old instance held.


// src: PC_PDB_2019 (hkSingleton<T>)
template <class T>
class hkSingleton
{
public:
    static void replaceInstance(T* t);
};

// src: PC_PDB_2019 (hkVtableClassRegistry, reduced)
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
};

extern hkVtableClassRegistry* hkSingleton_hkVtableClassRegistry_s_instance;   // hkSingleton<hkVtableClassRegistry>::s_instance

template <>
void hkSingleton<hkVtableClassRegistry>::replaceInstance(hkVtableClassRegistry* t)
{
    if (hkSingleton_hkVtableClassRegistry_s_instance)
    {
        hkSingleton_hkVtableClassRegistry_s_instance->removeReference();
    }
    hkSingleton_hkVtableClassRegistry_s_instance = t;
}
}   // namespace ns_hkSingleton_hkVtableClassRegistry_replaceInstance

// @f4 0x141506b60  Havok/common/base/reflection/registry/hkDynamicClassNameRegistry.h:33
namespace ns_hkDynamicClassNameRegistry_setName {
// src: PC_PDB_2019 0x141506b60
class hkDynamicClassNameRegistry {
public:
    virtual void setName(char const *);
};

void hkDynamicClassNameRegistry::setName(char const * name)
{
    *reinterpret_cast<char const **>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x10) = name;
}
}   // namespace ns_hkDynamicClassNameRegistry_setName

// @f4 0x142adfe90  Havok/common/serialize/util/hkBuiltinTypeRegistry.cpp:26
extern unsigned char hkBuiltinTypeRegistry_StaticLinkedClasses[];
extern unsigned char hkHavokCurrentClasses_hkHavokDefaultClassRegistry[];

void hkStaticClassNameRegistry_ctor(void*, void*, uint32_t, const char*);
void atexit_atonexit(void (*)());
void atexit_hkHavokCurrentClasses_hkHavokDefaultClassRegistry();

void init_hkHavokCurrentClasses_hkHavokDefaultClassRegistry(void*, void*, uint32_t value3)
{
    hkStaticClassNameRegistry_ctor(hkHavokCurrentClasses_hkHavokDefaultClassRegistry, hkBuiltinTypeRegistry_StaticLinkedClasses, value3 | 0xffffffff, "hk_2014.1.0-r1");
    atexit_atonexit(atexit_hkHavokCurrentClasses_hkHavokDefaultClassRegistry);
}

// @f4 0x142adfed0  Havok/common/serialize/util/hkBuiltinTypeRegistry.cpp:99
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkBuiltinTypeRegistry_m_next;
    extern float hkSingletonRegisterhkBuiltinTypeRegistry;
}

void init_hkSingletonRegisterhkBuiltinTypeRegistry() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkBuiltinTypeRegistry_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkBuiltinTypeRegistry;
}

// @f4 0x142bfc080
namespace ns_atexit_hkHavokCurrentClasses_hkHavokDefaultClassRegistry {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* hkHavokCurrentClasses_hkHavokDefaultClassRegistry;

void atexit_hkHavokCurrentClasses_hkHavokDefaultClassRegistry()
{
    hkHavokCurrentClasses_hkHavokDefaultClassRegistry = &hkBaseObject_vftable;
}
}   // namespace ns_atexit_hkHavokCurrentClasses_hkHavokDefaultClassRegistry
