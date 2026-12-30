// Functions of Havok/common/base/reflection/registry/hkVtableClassRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <malloc.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1417fb1e0  Havok/common/base/reflection/registry/hkVtableClassRegistry.cpp:22
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_insert_uint64(void*, void*, void*, void*);

void hkVtableClassRegistry_registerVtable(Object* apArg1, void* apArg2, void* apArg3)
{
    hkMapBase_insert_uint64(&apArg1->m10, hkContainerHeapAllocator_s_alloc, apArg2, apArg3);
}

// @f4 0x1417fb200  Havok/common/base/reflection/registry/hkVtableClassRegistry.cpp:40
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* target;
};

struct Context {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* target, void* value);
};

void hkVtableClassRegistry_registerList(Context* context, Item** items, void** values)
{
    Item** item = items;
    void** valueSlot = values;
    while (*item != 0) {
        void* value = *valueSlot;
        if (value == 0)
            break;
        void* target = (*item)->target;
        if (target != 0)
            context->unk20(target, value);
        ++item;
        ++valueSlot;
    }
}

// @f4 0x1417fb260  Havok/common/base/reflection/registry/hkVtableClassRegistry.cpp:55
namespace ns_hkVtableClassRegistry_merge {
class hkVtableClassRegistry : public hkReferencedObject, public hkSingleton<hkVtableClassRegistry>
{
public:
    virtual void registerVtable(const void* vtable, const hkClass* klass);
    virtual const hkClass* getClassFromVtable(const void* vtable);
    virtual const hkClass* getClassFromVirtualInstance(const void* obj) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

    void merge(const hkVtableClassRegistry& mergeFrom);

protected:
    hkPointerMap<const void*, const hkClass*> m_map;
};

// Merges all entries from mergeFrom, overwriting local entries.
// src: PC_PDB_2019 0x1417fb260
void hkVtableClassRegistry::merge(const hkVtableClassRegistry& mergeFrom)
{
    hkPointerMap<const void*, const hkClass*>::Iterator iter = mergeFrom.m_map.getIterator();
    while (mergeFrom.m_map.isValid(iter))
    {
        m_map.insert(mergeFrom.m_map.getKey(iter), mergeFrom.m_map.getValue(iter));
        iter = mergeFrom.m_map.getNext(iter);
    }
}
}   // namespace ns_hkVtableClassRegistry_merge

// @f4 0x1417fb330  Havok/common/base/reflection/registry/hkVtableClassRegistry.cpp:68
namespace ns_hkVtableClassRegistrycreate {
struct hkMapInit {
    void* m_elem;
    int m_numElems;
    int m_hashMod;
    hkMapInit() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
};

class hkVtableClassRegistry : public hkReferencedObject {
public:
    hkVtableClassRegistry() : m_map() {}
    virtual ~hkVtableClassRegistry() {}

    hkMapInit m_map;
};

hkVtableClassRegistry* hkVtableClassRegistrycreate() {
    return new hkVtableClassRegistry();
}
}   // namespace ns_hkVtableClassRegistrycreate

// @f4 0x142ae1eb0  Havok/common/base/reflection/registry/hkVtableClassRegistry.cpp:68
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkVtableClassRegistry_m_next;
    extern float hkSingletonRegisterhkVtableClassRegistry;
}

void init_hkSingletonRegisterhkVtableClassRegistry() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkVtableClassRegistry_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkVtableClassRegistry;
}
