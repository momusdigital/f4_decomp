// Functions of Havok/common/scenedata/classes/reflections/hkxAnimatedVectorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"

// @f4 0x141ab9510  Havok/common/scenedata/classes/reflections/hkxAnimatedVectorReflection.cpp:64
namespace ns_hkxAnimatedVector_staticClass {
extern unsigned char hkxAnimatedVectorClass[];

void* hkxAnimatedVector_staticClass()
{
    return hkxAnimatedVectorClass;
}
}   // namespace ns_hkxAnimatedVector_staticClass

// @f4 0x141ab9520  Havok/common/scenedata/classes/reflections/hkxAnimatedVectorReflection.cpp:71
extern uint8_t hkxAnimatedVector_vftable;

void finishLoadedObjecthkxAnimatedVector(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxAnimatedVector_vftable;
    }
}

// @f4 0x141ab9540  Havok/common/scenedata/classes/reflections/hkxAnimatedVectorReflection.cpp:77
namespace ns_cleanupLoadedObjecthkxAnimatedVector {
struct hkxAnimatedVector;

struct hkxAnimatedVector
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxAnimatedVector(hkxAnimatedVector* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxAnimatedVector

// @f4 0x141ab9550  Havok/common/scenedata/classes/reflections/hkxAnimatedVectorReflection.cpp:81
namespace ns_getVtablehkxAnimatedVector {
extern unsigned char hkxAnimatedVector_vftable[];

void* getVtablehkxAnimatedVector()
{
    return hkxAnimatedVector_vftable;
}
}   // namespace ns_getVtablehkxAnimatedVector

// @f4 0x141ab9560  Havok/common/scenedata/attributes/hkxAnimatedVector.h:27
namespace ns_hkxAnimatedVector_ctor {
struct hkxAnimatedVector;

struct hkxAnimatedVector
{
    void* m0; // +0x0
};

extern unsigned char hkxAnimatedVector_vftable[];

hkxAnimatedVector* hkxAnimatedVector_ctor(hkxAnimatedVector* apArg1)
{
    apArg1->m0 = hkxAnimatedVector_vftable;
    return apArg1;
}
}   // namespace ns_hkxAnimatedVector_ctor

// @f4 0x141ab9570
namespace ns_hkxAnimatedVector_dtor {
// addr: 0x1415d86a0
// src: reasoned from RTTI (hkBaseObject-derived array holder destructor)

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct hkxAnimatedVector {
    const void* const* vtable;
    uint64_t unk08;
    void* m_vectors_m_data;
    uint32_t m_vectors_m_size;
    int32_t m_vectors_m_capacityAndFlags;
};

void hkxAnimatedVector_dtor(hkxAnimatedVector* buffer)
{
    int32_t count = buffer->m_vectors_m_capacityAndFlags;
    buffer->m_vectors_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_vectors_m_data, bytes);
    }
    buffer->m_vectors_m_data = 0;
    buffer->m_vectors_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkxAnimatedVector_dtor

// @f4 0x141ab95e0  Havok/common/scenedata/attributes/hkxAnimatedVector.h:23
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxAnimatedVector_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141ab9630
namespace ns_hkxAnimatedVector_scalar_deleting_dtor {
struct hkxAnimatedVector;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct hkxAnimatedVector
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m_vectors_m_data; // +0x10
    int m_vectors_m_size; // +0x18
    int m_vectors_m_capacityAndFlags; // +0x1c
};

struct hkMemoryAllocator
{
    virtual void unk0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void unk0();
    virtual void blockAlloc();
    virtual void* blockFree(hkxAnimatedVector*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

hkxAnimatedVector* hkxAnimatedVector_scalar_deleting_dtor(hkxAnimatedVector* apArg1, int apArg2)
{
    int value = apArg1->m_vectors_m_capacityAndFlags;
    apArg1->m_vectors_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_vectors_m_data, (value & 0x3fffffff) * 4);
    }
    apArg1->m_vectors_m_data = 0;
    apArg1->m_vectors_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x28;
        if (apArg1->ma != 0xffff)
        {
            value3 = apArg1->ma;
        }
        Object3* result2 = (Object3*)(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->blockFree(apArg1, value3);
        value6 = value3;
    }
    return apArg1;
}
}   // namespace ns_hkxAnimatedVector_scalar_deleting_dtor

// @f4 0x142aeabd0  Havok/common/scenedata/classes/reflections/hkxAnimatedVectorReflection.cpp:61
namespace ns_init_hkxAnimatedVectorClass {
extern unsigned char hkxAnimatedVectorClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAnimatedVectorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedVectorClass()
{
    hkClass_ctor(hkxAnimatedVectorClass, "hkxAnimatedVector", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkxAnimatedVectorClass_Members, 2, 0, 0, 0, 2);
}
}   // namespace ns_init_hkxAnimatedVectorClass

// @f4 0x142aeac40  Havok/common/scenedata/classes/reflections/hkxAnimatedVectorReflection.cpp:44
extern uint64_t hkxAttributeHintEnum;
extern uint64_t hkxAnimatedVectorClass_Members_1_m_enum;

void init_hkxAnimatedVectorClass_Members()
{
    hkxAnimatedVectorClass_Members_1_m_enum = hkxAttributeHintEnum;
}

// @f4 0x142aeac50  Havok/common/scenedata/classes/reflections/hkxAnimatedVectorReflection.cpp:103
namespace ns_init_hkxAnimatedVectorTypeInfo {

extern uint64_t hkxAnimatedVectorTypeInfo_m_size;
extern const char* hkxAnimatedVectorTypeInfo;
extern void* hkxAnimatedVectorTypeInfo_m_vtable;
extern const char* hkxAnimatedVectorTypeInfo_m_scopedName;
extern void (*hkxAnimatedVectorTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxAnimatedVectorTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkxAnimatedVector();
void finishLoadedObjecthkxAnimatedVector();
void cleanupLoadedObjecthkxAnimatedVector();

// Fills a global class descriptor record.
void init_hkxAnimatedVectorTypeInfo()
{
    void* parent = getVtablehkxAnimatedVector();
    hkxAnimatedVectorTypeInfo_m_size = 0x28;
    hkxAnimatedVectorTypeInfo = "hkxAnimatedVector";
    hkxAnimatedVectorTypeInfo_m_scopedName = "!hkxAnimatedVector";
    hkxAnimatedVectorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxAnimatedVector;
    hkxAnimatedVectorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxAnimatedVector;
    hkxAnimatedVectorTypeInfo_m_vtable = parent;
}

}   // namespace ns_init_hkxAnimatedVectorTypeInfo
