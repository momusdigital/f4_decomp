// Functions of Havok/common/scenedata/material/hkxMaterial in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/HashSlot.h"
#include "shared/HkReferencedObject.h"

// @f4 0x141ab5f80  Havok/common/scenedata/material/hkxMaterial.cpp:38
namespace ns_hkxMaterial_addProperty {
class hkMemoryAllocator { public: virtual void Slot0(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator singleton





class hkxMaterial
{
public:
    struct Property { int m_key; int m_value; };

    hkBool hasProperty(int key) const;
    void addProperty(int key, int value);

    char pad00[200];
    hkArray<Property> m_properties;   // 0xc8
};

// src: PC_PDB_2019 0x141ab5f80
void hkxMaterial::addProperty(int key, int value)
{
    if (!hasProperty(key))
    {
        Property* p = m_properties.expandBy(1);
        p->m_key = key;
        p->m_value = value;
    }
}
}   // namespace ns_hkxMaterial_addProperty

// @f4 0x141ab6020  Havok/common/scenedata/material/hkxMaterial.cpp:50
namespace ns_hkxMaterial_getProperty {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Property
{
    int32_t unknown000;
    int32_t unknown004;
};

class hkxMaterial
{
public:
    unsigned int getProperty(int propertyName) const;

    uint8_t unknown000[0xc8];
    Property* properties;
    int32_t propertyCount;
};

unsigned int hkxMaterial::getProperty(int key) const
{
    int32_t last = propertyCount - 1;
    int64_t index = last;
    if (last < 0)
        return -1;

    Property* property = properties + index;
    do
    {
        if (property->unknown000 == key)
            return property->unknown004;
        --property;
        --index;
    } while (index >= 0);

    return -1;
}
}   // namespace ns_hkxMaterial_getProperty

// @f4 0x141ab6060  Havok/common/scenedata/material/hkxMaterial.cpp:67
// src: PC_PDB_2019 0x141ab6060


class hkxMaterial
{
public:
    struct Property
    {
        uint32_t m_key;
        uint32_t m_value;
    };

    char m_baseData[0xc8];
    Property* m_properties;
    int m_propertyCount;
    int m_propertyCapacityAndFlags;

    hkBool hasProperty(int key) const;
};

hkBool hkxMaterial::hasProperty(int key) const
{
    for (int i = m_propertyCount - 1; i >= 0; i--)
    {
        if (m_properties[i].m_key == (uint32_t)key)
        {
            return true;
        }
    }
    return false;
}

// @f4 0x141ab6630
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object2
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hkxMaterial_TextureStage_operator_assign(Object2* apArg1, Object* apArg2)
{
    if (apArg1 != (void*)apArg2)
    {
        void* value2 = apArg2->m0;
        if (apArg2->m0 != 0)
        {
            void* value = apArg2->m0;
            HkAddReference(apArg2->m0);
            value2 = value;
        }
        if (apArg1->m0 != 0)
        {
            HkRemoveReference(apArg1->m0);
        }
        apArg1->m0 = value2;
    }
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    return apArg1;
}

// @f4 0x141ab67c0  Havok/common/base/container/array/hkarray.inl:351
namespace ns_hkArrayBase_hkxMaterial_Property_expandBy {
struct Buffer {
    uint64_t* data;
    int32_t count;
    int32_t capacity;
};

extern "C" void hkArrayUtil_reserve(uint32_t* amount, void* source, Buffer* buffer, int32_t requiredCapacity, int32_t elementSize);

uint64_t* hkArrayBase_hkxMaterial_Property_expandBy(Buffer* object, void* alloc, uint32_t count)
{
    int64_t index = object->count;
    int32_t capacity = object->capacity & 0x3fffffff;
    int32_t required = (int32_t)(index + count);
    if (capacity < required) {
        capacity += capacity;
        if (required < capacity) required = capacity;
        uint32_t newCount;
        hkArrayUtil_reserve(&newCount, alloc, object, required, 8);
    }
    uint64_t* data = object->data;
    object->count += (int32_t)count;
    return data + index;
}
}   // namespace ns_hkArrayBase_hkxMaterial_Property_expandBy

// @f4 0x141ab6830  Havok/common/base/container/array/hkarray.inl:76
namespace ns_hkArrayBase_hkxMaterial_Property_reserve {
struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkxMaterial_Property_reserve(HashTable* table, HashSlot* slot, void* alloc, int n)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < n)
    {
        const int doubled = count * 2;
        if (n < doubled)
            n = doubled;
        hkArrayUtil_reserve(slot, alloc, table, n, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkxMaterial_Property_reserve

// @f4 0x141ab6890  Havok/common/base/container/array/hkarray.h:352
namespace ns_hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct Property { char bytes[8]; };
struct hkArrayStub {
    Property *data; int size; int capacityAndFlags;
    Property *hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy(int n);
};
Property *hkArrayStub::hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 8);
    }
    Property *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_hkxMaterial_Property_hkContainerHeapAllocator_expandBy
