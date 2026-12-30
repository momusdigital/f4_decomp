// Functions of Havok/common/serialize/util/hkLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "shared/HashSlot.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417487e0  Havok/common/serialize/util/hkLoader.cpp:35
namespace ns_hkLoader_load_char {
struct hkBuiltinTypeRegistry
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* getTypeInfoRegistry();
};

struct hkLoader
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48(void* arg, void* result);
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkLoader_load_char(hkLoader* self, void* filename)
{
    void* result = hkSingleton_hkBuiltinTypeRegistry_s_instance->getTypeInfoRegistry();
    self->unk48(filename, result);
}
}   // namespace ns_hkLoader_load_char

// @f4 0x141748820  Havok/common/serialize/util/hkLoader.cpp:40
namespace ns_hkLoader_load_hkStreamReader {
class hkStreamReader;
struct hkBuiltinTypeRegistry
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* acquire();
};

struct hkLoader
{
    virtual void unk00();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void invoke(void* arg, void* value);
};

extern hkBuiltinTypeRegistry* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void hkLoader_load_hkStreamReader(hkLoader* handler, hkStreamReader* streamIn)
{
    void* value = hkSingleton_hkBuiltinTypeRegistry_s_instance->acquire();
    handler->invoke(streamIn, value);
}
}   // namespace ns_hkLoader_load_hkStreamReader

// @f4 0x141748860  Havok/common/serialize/util/hkLoader.cpp:45
namespace ns_hkLoader_load_char_hkTypeInfoRegistry {
class hkTypeInfoRegistry;
struct hkLoader;

struct hkLoader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void vf4();
    virtual void vf5(void*, void*, void*);
};

extern unsigned char hkRootLevelContainerClass[];

void hkLoader_load_char_hkTypeInfoRegistry(hkLoader* apArg1, void* filename, hkTypeInfoRegistry* finish)
{
    apArg1->vf5(filename, hkRootLevelContainerClass, finish);
}
}   // namespace ns_hkLoader_load_char_hkTypeInfoRegistry

// @f4 0x141748880  Havok/common/serialize/util/hkLoader.cpp:50
namespace ns_hkLoader_load_hkStreamReader_hkTypeInfoRegistry {
class hkStreamReader;
class hkTypeInfoRegistry;
struct hkLoader;

struct hkLoader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void vf4(void*, void*, void*);
};

extern unsigned char hkRootLevelContainerClass[];

void hkLoader_load_hkStreamReader_hkTypeInfoRegistry(hkLoader* apArg1, hkStreamReader* streamIn, hkTypeInfoRegistry* finish)
{
    apArg1->vf4(streamIn, hkRootLevelContainerClass, finish);
}
}   // namespace ns_hkLoader_load_hkStreamReader_hkTypeInfoRegistry

// @f4 0x1417488a0  Havok/common/serialize/util/hkLoader.cpp:55
namespace ns_hkLoader_load_char_hkClass {
struct GlobalObject;

extern GlobalObject* hkSingleton_hkBuiltinTypeRegistry_s_instance;

struct ManagerVtbl
{
    uint8_t unk00[0x20];
    void* (*resolve)(void* self, void* key, void* arg);
};

struct Manager
{
    ManagerVtbl* vtbl;
};

struct TargetVtbl
{
    uint8_t unk00[0x28];
    void* (*apply)(void* self, void* key, void* arg, void* resolved);
};

struct hkLoader
{
    TargetVtbl* vtbl;
};

void* hkLoader_load_char_hkClass(hkLoader* target, void* filename, void* expectedTopLevelClass)
{
    Manager* manager = (Manager*)hkSingleton_hkBuiltinTypeRegistry_s_instance;
    void* resolved = manager->vtbl->resolve(manager, filename, expectedTopLevelClass);

    return target->vtbl->apply(target, filename, expectedTopLevelClass, resolved);
}
}   // namespace ns_hkLoader_load_char_hkClass

// @f4 0x1417488f0  Havok/common/serialize/util/hkLoader.cpp:62
namespace ns_hkLoader_load_hkStreamReader_hkClass {
class hkStreamReader;
struct ServiceVtbl
{
    uint8_t unk00[0x20];
    void* (*get)(void* self);
};

struct Service
{
    ServiceVtbl* vtbl;
};

struct CallerVtbl
{
    uint8_t unk00[0x20];
    void* (*dispatch)(void* self, void* arg1, void* arg2, void* value);
};

struct hkLoader
{
    CallerVtbl* vtbl;
};

extern Service* hkSingleton_hkBuiltinTypeRegistry_s_instance;

void* hkLoader_load_hkStreamReader_hkClass(hkLoader* caller, hkStreamReader* reader, void* expectedTopLevelClass)
{
    void* value = hkSingleton_hkBuiltinTypeRegistry_s_instance->vtbl->get(hkSingleton_hkBuiltinTypeRegistry_s_instance);
    return caller->vtbl->dispatch(caller, reader, expectedTopLevelClass, value);
}
}   // namespace ns_hkLoader_load_hkStreamReader_hkClass

// @f4 0x141748940  Havok/common/serialize/util/hkLoader.cpp:69
namespace ns_hkLoader_load_char_hkClass_hkTypeInfoRegistry {
class hkTypeInfoRegistry;
struct Object;
struct hkLoader;

struct Object
{
    unsigned char m0; // +0x0
};

struct hkLoader
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void* vf4(void*, void*, void*);
};

struct StackObj28
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void* hkIstream_ctor_char(void*, void*, void*, void*);
void* hkIstream_dtor(void*);
Object* hkIstream_isOk(void*, void*);

void* hkLoader_load_char_hkClass_hkTypeInfoRegistry(hkLoader* apArg1, void* filename, void* expectedClass, hkTypeInfoRegistry* finish)
{
    StackObj28 fileIn;
    unsigned char tmp2[8];
    hkIstream_ctor_char(&fileIn, filename, expectedClass, finish);
    Object* result2 = (Object*)(hkIstream_isOk(&fileIn, tmp2));
    void* value5;
    if (result2->m0 != 0)
    {
        void* result3 = apArg1->vf4(fileIn.m10, expectedClass, finish);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    hkIstream_dtor(&fileIn);
    return value5;
}
}   // namespace ns_hkLoader_load_char_hkClass_hkTypeInfoRegistry

// @f4 0x141748ad0  Havok/common/serialize/util/hkSerializeUtil.h:37
struct ErrorDetails;

struct ErrorDetails
{
    int id; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkSerializeUtil_ErrorDetails_ctor(ErrorDetails* apArg1)
{
    apArg1->id = 0;
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}

// @f4 0x141748b20  Havok/common/base/container/array/hkarray.inl:76
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkResource_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}

// @f4 0x141748b70  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hkResource_setSize {
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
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

// src: PC_PDB_2019 0x141748b70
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
}   // namespace ns_hkArrayBase_hkResource_setSize

// @f4 0x141748be0  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_hkResource_hkContainerHeapAllocator_setSize {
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

// src: PC_PDB_2019 0x141748be0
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
}   // namespace ns_hkArray_hkResource_hkContainerHeapAllocator_setSize
