// Functions of Havok/common/scenedata/classes/reflections/hkxAnimatedFloatReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"

// @f4 0x141ab9340  Havok/common/scenedata/classes/reflections/hkxAnimatedFloatReflection.cpp:71
namespace ns_finishLoadedObjecthkxAnimatedFloat {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkxAnimatedFloat_vftable;

void finishLoadedObjecthkxAnimatedFloat(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkxAnimatedFloat_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkxAnimatedFloat

// @f4 0x141ab9360  Havok/common/scenedata/classes/reflections/hkxAnimatedFloatReflection.cpp:77
namespace ns_cleanupLoadedObjecthkxAnimatedFloat {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkxAnimatedFloat;

struct hkxAnimatedFloat
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxAnimatedFloat(hkxAnimatedFloat* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkxAnimatedFloat

// @f4 0x141ab9370  Havok/common/scenedata/classes/reflections/hkxAnimatedFloatReflection.cpp:81
extern unsigned char hkxAnimatedFloat_vftable[];

void* getVtablehkxAnimatedFloat()
{
    return hkxAnimatedFloat_vftable;
}

// @f4 0x141ab9380  Havok/common/base/types/hkBaseTypes.h:749
// src: PC_PDB_2019 0x141ab9380  hkEnum<hkxAttribute::Hint,unsigned char>::hkEnum<hkxAttribute::Hint,unsigned char>()
struct hkEnum_hkxAttribute_Hint_unsigned_char_ctor
{
    hkEnum_hkxAttribute_Hint_unsigned_char_ctor();
};

hkEnum_hkxAttribute_Hint_unsigned_char_ctor::hkEnum_hkxAttribute_Hint_unsigned_char_ctor()
{
}

// @f4 0x141ab9390  Havok/common/scenedata/attributes/hkxAnimatedFloat.h:27
namespace ns_hkxAnimatedFloat_ctor {
struct hkxAnimatedFloat;

struct hkxAnimatedFloat
{
    void* m0; // +0x0
};

extern unsigned char hkxAnimatedFloat_vftable[];

hkxAnimatedFloat* hkxAnimatedFloat_ctor(hkxAnimatedFloat* apArg1)
{
    apArg1->m0 = hkxAnimatedFloat_vftable;
    return apArg1;
}
}   // namespace ns_hkxAnimatedFloat_ctor

// @f4 0x141ab93a0
namespace ns_hkxAnimatedFloat_dtor {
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

struct hkxAnimatedFloat {
    const void* const* vtable;
    uint64_t unk08;
    void* m_floats_m_data;
    uint32_t m_floats_m_size;
    int32_t m_floats_m_capacityAndFlags;
};

void hkxAnimatedFloat_dtor(hkxAnimatedFloat* buffer)
{
    int32_t count = buffer->m_floats_m_capacityAndFlags;
    buffer->m_floats_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->m_floats_m_data, bytes);
    }
    buffer->m_floats_m_data = 0;
    buffer->m_floats_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = hkBaseObject_vftable;
}
}   // namespace ns_hkxAnimatedFloat_dtor

// @f4 0x141ab9410  Havok/common/scenedata/attributes/hkxAnimatedFloat.h:23
namespace ns_hkxAnimatedFloat_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkxAnimatedFloat_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkxAnimatedFloat_operator_delete

// @f4 0x141ab9460
namespace ns_hkxAnimatedFloat_scalar_deleting_dtor {
struct hkxAnimatedFloat;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct hkxAnimatedFloat
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    void* m_floats_m_data; // +0x10
    int m_floats_m_size; // +0x18
    int m_floats_m_capacityAndFlags; // +0x1c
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
    virtual void* blockFree(hkxAnimatedFloat*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

hkxAnimatedFloat* hkxAnimatedFloat_scalar_deleting_dtor(hkxAnimatedFloat* apArg1, int apArg2)
{
    int value = apArg1->m_floats_m_capacityAndFlags;
    apArg1->m_floats_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_floats_m_data, (value & 0x3fffffff) * 4);
    }
    apArg1->m_floats_m_data = 0;
    apArg1->m_floats_m_capacityAndFlags = 0x80000000;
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
}   // namespace ns_hkxAnimatedFloat_scalar_deleting_dtor

// @f4 0x141ab9500  Havok/common/scenedata/attributes/hkxAnimatedFloat.h:29
extern unsigned char hkxAnimatedFloatClass[];

void* hkxAnimatedFloat_getClassType()
{
    return hkxAnimatedFloatClass;
}

// @f4 0x142aeaaf0  Havok/common/scenedata/classes/reflections/hkxAnimatedFloatReflection.cpp:61
namespace ns_init_hkxAnimatedFloatClass {
extern unsigned char hkxAnimatedFloatClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkxAnimatedFloatClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxAnimatedFloatClass()
{
    hkClass_ctor(hkxAnimatedFloatClass, "hkxAnimatedFloat", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkxAnimatedFloatClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hkxAnimatedFloatClass

// @f4 0x142aeab60  Havok/common/scenedata/classes/reflections/hkxAnimatedFloatReflection.cpp:44
extern uint64_t hkxAttributeHintEnum;
extern uint64_t hkxAnimatedFloatClass_Members_1_m_enum;

void init_hkxAnimatedFloatClass_Members()
{
    hkxAnimatedFloatClass_Members_1_m_enum = hkxAttributeHintEnum;
}

// @f4 0x142aeab70  Havok/common/scenedata/classes/reflections/hkxAnimatedFloatReflection.cpp:103
namespace ns_init_hkxAnimatedFloatTypeInfo {

extern uint64_t hkxAnimatedFloatTypeInfo_m_size;
extern const char* hkxAnimatedFloatTypeInfo;
extern void* hkxAnimatedFloatTypeInfo_m_vtable;
extern const char* hkxAnimatedFloatTypeInfo_m_scopedName;
extern void (*hkxAnimatedFloatTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkxAnimatedFloatTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkxAnimatedFloat();
void finishLoadedObjecthkxAnimatedFloat();
void cleanupLoadedObjecthkxAnimatedFloat();

// Fills a global class descriptor record.
void init_hkxAnimatedFloatTypeInfo()
{
    void* parent = getVtablehkxAnimatedFloat();
    hkxAnimatedFloatTypeInfo_m_size = 0x28;
    hkxAnimatedFloatTypeInfo = "hkxAnimatedFloat";
    hkxAnimatedFloatTypeInfo_m_scopedName = "!hkxAnimatedFloat";
    hkxAnimatedFloatTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkxAnimatedFloat;
    hkxAnimatedFloatTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkxAnimatedFloat;
    hkxAnimatedFloatTypeInfo_m_vtable = parent;
}

}   // namespace ns_init_hkxAnimatedFloatTypeInfo
