// Functions of Havok/common/scenedata/classes/reflections/hkxAnimatedQuaternionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"

// @f4 0x141ab96e0  Havok/common/scenedata/classes/reflections/hkxAnimatedQuaternionReflection.cpp:67
namespace ns_finishLoadedObjecthkxAnimatedQuaternion {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkxAnimatedQuaternion_vftable;

void finishLoadedObjecthkxAnimatedQuaternion(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxAnimatedQuaternion_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxAnimatedQuaternion

// @f4 0x141ab9700  Havok/common/scenedata/classes/reflections/hkxAnimatedQuaternionReflection.cpp:73
namespace ns_cleanupLoadedObjecthkxAnimatedQuaternion {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkxAnimatedQuaternion;

struct hkxAnimatedQuaternion
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAnimatedQuaternion(hkxAnimatedQuaternion* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxAnimatedQuaternion

// @f4 0x141ab9710  Havok/common/scenedata/classes/reflections/hkxAnimatedQuaternionReflection.cpp:77
extern unsigned char hkxAnimatedQuaternion_vftable[];

void* getVtablehkxAnimatedQuaternion()
{
    return hkxAnimatedQuaternion_vftable;
}

// @f4 0x141ab9720  Havok/common/scenedata/attributes/hkxAnimatedQuaternion.h:25
namespace ns_hkxAnimatedQuaternion_ctor {
struct hkxAnimatedQuaternion;

struct hkxAnimatedQuaternion
{
    void* m0; // +0x0
};

extern unsigned char hkxAnimatedQuaternion_vftable[];

hkxAnimatedQuaternion* hkxAnimatedQuaternion_ctor(hkxAnimatedQuaternion* apArg1)
{
    apArg1->m0 = hkxAnimatedQuaternion_vftable;
    return apArg1;
}
}   // namespace ns_hkxAnimatedQuaternion_ctor

// @f4 0x141ab9730
namespace ns_hkxAnimatedQuaternion_dtor {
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

struct hkxAnimatedQuaternion {
    const void* const* vtable;
    uint64_t unk08;
    void* m_quaternions_m_data;
    uint32_t m_quaternions_m_size;
    int32_t m_quaternions_m_capacityAndFlags;
};

void hkxAnimatedQuaternion_dtor(hkxAnimatedQuaternion* buffer)
{
    int32_t count = buffer->m_quaternions_m_capacityAndFlags;
    buffer->m_quaternions_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_quaternions_m_data, bytes);
    }
    buffer->m_quaternions_m_data = 0;
    buffer->m_quaternions_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkxAnimatedQuaternion_dtor

// @f4 0x141ab97a0  Havok/common/scenedata/attributes/hkxAnimatedQuaternion.h:21
namespace ns_hkxAnimatedQuaternion_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxAnimatedQuaternion_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkxAnimatedQuaternion_operator_delete

// @f4 0x141ab97f0
namespace ns_hkxAnimatedQuaternion_scalar_deleting_dtor {
struct hkxAnimatedQuaternion;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct hkxAnimatedQuaternion
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m_quaternions_m_data; // +0x10
    int m_quaternions_m_size; // +0x18
    int m_quaternions_m_capacityAndFlags; // +0x1c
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
    virtual void* blockFree(hkxAnimatedQuaternion*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

hkxAnimatedQuaternion* hkxAnimatedQuaternion_scalar_deleting_dtor(hkxAnimatedQuaternion* apArg1, int apArg2)
{
    int value = apArg1->m_quaternions_m_capacityAndFlags;
    apArg1->m_quaternions_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_quaternions_m_data, (value & 0x3fffffff) * 4);
    }
    apArg1->m_quaternions_m_data = 0;
    apArg1->m_quaternions_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    int value6 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value3 = 0x20;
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
}   // namespace ns_hkxAnimatedQuaternion_scalar_deleting_dtor

// @f4 0x142aeacb0  Havok/common/scenedata/classes/reflections/hkxAnimatedQuaternionReflection.cpp:57
extern unsigned char hkxAnimatedQuaternionClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAnimatedQuaternionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedQuaternionClass()
{
    hkClass_ctor(hkxAnimatedQuaternionClass, "hkxAnimatedQuaternion", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkxAnimatedQuaternionClass_Members, 1, 0, 0, 0, 2);
}

// @f4 0x142aead20  Havok/common/scenedata/classes/reflections/hkxAnimatedQuaternionReflection.cpp:99
namespace ns_init_hkxAnimatedQuaternionTypeInfo {
// src: Havok 2014 SDK (class name hkxAnimatedQuaternion)
// Static records of the hkxAnimatedQuaternion class: name, memory-tracker name, value, and object size.
extern const char* hkxAnimatedQuaternionTypeInfo;
extern const char* hkxAnimatedQuaternionTypeInfo_m_scopedName;
extern void* hkxAnimatedQuaternionTypeInfo_m_finishLoadedObjectFunction;
extern void* hkxAnimatedQuaternionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkxAnimatedQuaternionTypeInfo_m_vtable;
extern int64_t hkxAnimatedQuaternionTypeInfo_m_size;
extern char finishLoadedObjecthkxAnimatedQuaternion;
extern char cleanupLoadedObjecthkxAnimatedQuaternion;
void* getVtablehkxAnimatedQuaternion(void);

// Fills the static class record for hkxAnimatedQuaternion (32-byte object).
void init_hkxAnimatedQuaternionTypeInfo(void) {
  void* parent = getVtablehkxAnimatedQuaternion();
  hkxAnimatedQuaternionTypeInfo_m_size = 0x20;
  hkxAnimatedQuaternionTypeInfo = "hkxAnimatedQuaternion";
  hkxAnimatedQuaternionTypeInfo_m_scopedName = "!hkxAnimatedQuaternion";
  hkxAnimatedQuaternionTypeInfo_m_finishLoadedObjectFunction = &finishLoadedObjecthkxAnimatedQuaternion;
  hkxAnimatedQuaternionTypeInfo_m_cleanupLoadedObjectFunction = &cleanupLoadedObjecthkxAnimatedQuaternion;
  hkxAnimatedQuaternionTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkxAnimatedQuaternionTypeInfo
