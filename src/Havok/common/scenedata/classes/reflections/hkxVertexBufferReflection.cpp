// Functions of Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <stdint.h>
#include <cstdint>

// @f4 0x141a97930  Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection.cpp:78
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkxVertexBufferVertexData() {
}

// @f4 0x141a97940  Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection.cpp:84
void hkxVertexBuffer_VertexData_dtor();

void cleanupLoadedObjecthkxVertexBufferVertexData(void)
{
    hkxVertexBuffer_VertexData_dtor();
    return;
}

// @f4 0x141a97950  Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection.cpp:133
void hkxVertexBuffer_ctor(void* object);

void finishLoadedObjecthkxVertexBuffer(void* object)
{
    if (object != 0)
        hkxVertexBuffer_ctor(object);
}

// @f4 0x141a97970  Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection.cpp:139
namespace ns_cleanupLoadedObjecthkxVertexBuffer {
struct hkxVertexBuffer;

struct hkxVertexBuffer
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxVertexBuffer(hkxVertexBuffer* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxVertexBuffer

// @f4 0x141a97980  Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection.cpp:143
void hkxVertexBuffer_ctor(void*, int);

void* getVtablehkxVertexBuffer(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    struct { void* m0; uint8_t pad[0x88]; } tmp_o;
    void*& tmp = tmp_o.m0;
    hkxVertexBuffer_ctor(&tmp, 0);
    return tmp;
}

// @f4 0x141a979d0
namespace ns_hkxVertexBuffer_VertexData_dtor {
struct VertexData;
struct hkMemoryAllocator;

struct VertexData
{
    void* m_vectorData_m_data; // +0x0
    int m_vectorData_m_size; // +0x8
    int m_vectorData_m_capacityAndFlags; // +0xc
    void* m_floatData_m_data; // +0x10
    int m_floatData_m_size; // +0x18
    int m_floatData_m_capacityAndFlags; // +0x1c
    void* m_uint32Data_m_data; // +0x20
    int m_uint32Data_m_size; // +0x28
    int m_uint32Data_m_capacityAndFlags; // +0x2c
    void* m_uint16Data_m_data; // +0x30
    int m_uint16Data_m_size; // +0x38
    int m_uint16Data_m_capacityAndFlags; // +0x3c
    void* m_uint8Data_m_data; // +0x40
    int m_uint8Data_m_size; // +0x48
    int m_uint8Data_m_capacityAndFlags; // +0x4c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkxVertexBuffer_VertexData_dtor(VertexData* apArg1)
{
    int value = apArg1->m_uint8Data_m_capacityAndFlags;
    apArg1->m_uint8Data_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_uint8Data_m_data, value & 0x3fffffff);
    }
    apArg1->m_uint8Data_m_data = 0;
    apArg1->m_uint8Data_m_capacityAndFlags = 0x80000000;
    int value2 = (&apArg1->m_uint16Data_m_capacityAndFlags)[0];
    apArg1->m_uint16Data_m_size = 0;
    if (value2 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_uint16Data_m_data, (value2 & 0x3fffffff) + (value2 & 0x3fffffff));
    }
    apArg1->m_uint16Data_m_data = 0;
    (&apArg1->m_uint16Data_m_capacityAndFlags)[0] = 0x80000000;
    int value3 = apArg1->m_uint32Data_m_capacityAndFlags;
    apArg1->m_uint32Data_m_size = 0;
    if (value3 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_uint32Data_m_data, (value3 & 0x3fffffff) * 4);
    }
    apArg1->m_uint32Data_m_data = 0;
    apArg1->m_uint32Data_m_capacityAndFlags = 0x80000000;
    int value4 = (&apArg1->m_floatData_m_capacityAndFlags)[0];
    apArg1->m_floatData_m_size = 0;
    if (value4 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_floatData_m_data, (value4 & 0x3fffffff) * 4);
    }
    apArg1->m_floatData_m_data = 0;
    (&apArg1->m_floatData_m_capacityAndFlags)[0] = 0x80000000;
    int value5 = apArg1->m_vectorData_m_capacityAndFlags;
    apArg1->m_vectorData_m_size = 0;
    if (value5 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_vectorData_m_data, (value5 & 0x3fffffff) * 4);
    }
    apArg1->m_vectorData_m_capacityAndFlags = 0x80000000;
    (&apArg1->m_vectorData_m_data)[0] = 0;
}
}   // namespace ns_hkxVertexBuffer_VertexData_dtor

// @f4 0x141a97b20  Havok/common/scenedata/mesh/hkxVertexBuffer.h:59
namespace ns_hkxVertexBuffer_VertexData_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator
{
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree(void* object, uint32_t size);
};

struct ThreadContext
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* worker;
};

void hkxVertexBuffer_VertexData_operator_delete(void* p)
{
    if (p == 0)
        return;

    ThreadContext* context = (ThreadContext*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator* worker = context->worker;
    worker->blockFree(p, 0x68);
}
}   // namespace ns_hkxVertexBuffer_VertexData_operator_delete

// @f4 0x141a97b60
namespace ns_hkxVertexBuffer_VertexData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkxVertexBuffer_VertexData_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    hkxVertexBuffer_VertexData_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x68);
    }
    return self;
}
}   // namespace ns_hkxVertexBuffer_VertexData_scalar_deleting_dtor

// @f4 0x142ae9be0  Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection.cpp:123
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkxVertexBufferClass;
extern const hkClass hkReferencedObjectClass_2;
extern const hkClassMember hkxVertexBuffer_Members;

hkClass* hkClass_ctor(hkClass* descriptor, const char* name, const hkClass* parent,
                       int32_t objectSize, const hkClassInterface* interfaces,
                       int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
                       const hkClassMember* members, int32_t memberCount, const void* defaults,
                       const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkxVertexBufferClass()
{
    hkClass_ctor(&hkxVertexBufferClass, "hkxVertexBuffer", &hkReferencedObjectClass_2,
                  0x88, 0, 0, 0, 0, &hkxVertexBuffer_Members, 2, 0, 0, 0, 1);
}

// @f4 0x142ae9c50  Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection.cpp:165
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkxVertexBuffer();
void finishLoadedObjecthkxVertexBuffer();
void cleanupLoadedObjecthkxVertexBuffer();

extern const char* hkxVertexBufferTypeInfo;
extern const char* hkxVertexBufferTypeInfo_m_scopedName;
extern void (*hkxVertexBufferTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxVertexBufferTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkxVertexBufferTypeInfo_m_vtable;
extern uint64_t hkxVertexBufferTypeInfo_m_size;

void init_hkxVertexBufferTypeInfo()
{
    void* parent = getVtablehkxVertexBuffer();
    hkxVertexBufferTypeInfo_m_size = 0x88;
    hkxVertexBufferTypeInfo = "hkxVertexBuffer";
    hkxVertexBufferTypeInfo_m_scopedName = "!hkxVertexBuffer";
    hkxVertexBufferTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxVertexBuffer;
    hkxVertexBufferTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxVertexBuffer;
    hkxVertexBufferTypeInfo_m_vtable = parent;
}

// @f4 0x142ae9cb0  Havok/common/scenedata/classes/reflections/hkxVertexBufferReflection.cpp:68
extern unsigned char hkxVertexBuffer_VertexDataClass_Members[];
extern unsigned char hkxVertexBufferVertexDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxVertexBufferVertexDataClass()
{
    hkClass_ctor(hkxVertexBufferVertexDataClass, "hkxVertexBufferVertexData", 0, 104, 0, 0, 0, 0, hkxVertexBuffer_VertexDataClass_Members, 11, 0, 0, 0, 2);
}
