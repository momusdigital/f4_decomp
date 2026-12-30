// Functions of Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/ValueBuffer.h"
#include "shared/hkObj.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e07170  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:62
namespace ns_hknpTyremarkPoint_staticClass {
extern unsigned char hknpTyremarkPointClass[];

void* hknpTyremarkPoint_staticClass()
{
    return hknpTyremarkPointClass;
}
}   // namespace ns_hknpTyremarkPoint_staticClass

// @f4 0x141e07180  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:187
extern unsigned char hknpTyremarksWheelClass[];

void* hknpTyremarksWheel_staticClass()
{
    return hknpTyremarksWheelClass;
}

// @f4 0x141e07190  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:118
namespace ns_hknpTyremarksInfo_staticClass {
extern unsigned char hknpTyremarksInfoClass[];

void* hknpTyremarksInfo_staticClass()
{
    return hknpTyremarksInfoClass;
}
}   // namespace ns_hknpTyremarksInfo_staticClass

// @f4 0x141e071a0  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:69
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthknpTyremarkPoint() {
}

// @f4 0x141e071b0  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:75
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpTyremarkPoint() {
}

// @f4 0x141e071c0  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:125
extern uint8_t hknpTyremarksInfo_vftable;

void finishLoadedObjecthknpTyremarksInfo(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpTyremarksInfo_vftable;
    }
}

// @f4 0x141e071e0  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:131
namespace ns_cleanupLoadedObjecthknpTyremarksInfo {
struct hknpTyremarksInfo;

struct hknpTyremarksInfo
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpTyremarksInfo(hknpTyremarksInfo* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpTyremarksInfo

// @f4 0x141e071f0  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:135
namespace ns_getVtablehknpTyremarksInfo {
extern unsigned char hknpTyremarksInfo_vftable[];

void* getVtablehknpTyremarksInfo()
{
    return hknpTyremarksInfo_vftable;
}
}   // namespace ns_getVtablehknpTyremarksInfo

// @f4 0x141e07200  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:194
extern uint8_t hknpTyremarksWheel_vftable;

void finishLoadedObjecthknpTyremarksWheel(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpTyremarksWheel_vftable;
    }
}

// @f4 0x141e07220  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:200
namespace ns_cleanupLoadedObjecthknpTyremarksWheel {
struct hknpTyremarksWheel;

struct hknpTyremarksWheel
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpTyremarksWheel(hknpTyremarksWheel* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpTyremarksWheel

// @f4 0x141e07230  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:204
namespace ns_getVtablehknpTyremarksWheel {
extern unsigned char hknpTyremarksWheel_vftable[];

void* getVtablehknpTyremarksWheel()
{
    return hknpTyremarksWheel_vftable;
}
}   // namespace ns_getVtablehknpTyremarksWheel

// @f4 0x141e07240  Havok/common/base/container/array/hkArrayUtil.inl:61
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpTyremarksWheel() {
}

// @f4 0x141e07250  Havok/common/base/container/array/hkArrayUtil.inl:66
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpTyremarkPoint() {
}

// @f4 0x141e07260  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_ctor {
struct Obj
{
    void* hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_ctor();
};

void* Obj::hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_ctor()
{
    return this;
}
}   // namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_ctor

// @f4 0x141e07270  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_ctor {
struct Obj
{
    void* hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_ctor();
};

void* Obj::hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_ctor()
{
    return this;
}
}   // namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_ctor

// @f4 0x141e07280  Havok/common/base/container/array/hkarray.h:291
class hknpTyremarkPoint {
public:
    hknpTyremarkPoint(class hkFinishLoadedObjectFlag);
};

hknpTyremarkPoint::hknpTyremarkPoint(class hkFinishLoadedObjectFlag)
{
}

// @f4 0x141e07290  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_hknpTyremarkPoint_ctor {
struct Obj
{
    void* hkArrayBase_hknpTyremarkPoint_ctor();
};

void* Obj::hkArrayBase_hknpTyremarkPoint_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpTyremarkPoint_ctor

// @f4 0x141e072a0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.h:36
namespace ns_hknpTyremarkPoint_ctor_hkFinishLoadedObjectFlag {
struct hknpTyremarkPoint
{
    void* hknpTyremarkPoint_ctor_hkFinishLoadedObjectFlag();
};

void* hknpTyremarkPoint::hknpTyremarkPoint_ctor_hkFinishLoadedObjectFlag()
{
    return this;
}
}   // namespace ns_hknpTyremarkPoint_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e072b0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.h:104
namespace ns_hknpTyremarksInfo_ctor_hkFinishLoadedObjectFlag {
struct hknpTyremarksInfo;

struct hknpTyremarksInfo
{
    void* m0; // +0x0
};

extern unsigned char hknpTyremarksInfo_vftable[];

hknpTyremarksInfo* hknpTyremarksInfo_ctor(hknpTyremarksInfo* apArg1)
{
    apArg1->m0 = hknpTyremarksInfo_vftable;
    return apArg1;
}
}   // namespace ns_hknpTyremarksInfo_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e072c0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.h:65
namespace ns_hknpTyremarksWheel_ctor_hkFinishLoadedObjectFlag {
struct hknpTyremarksWheel;

struct hknpTyremarksWheel
{
    void* m0; // +0x0
};

extern unsigned char hknpTyremarksWheel_vftable[];

hknpTyremarksWheel* hknpTyremarksWheel_ctor_hkFinishLoadedObjectFlag(hknpTyremarksWheel* apArg1)
{
    apArg1->m0 = hknpTyremarksWheel_vftable;
    return apArg1;
}
}   // namespace ns_hknpTyremarksWheel_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e072d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141e072d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_dtor

// @f4 0x141e07330  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141e07330)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_dtor

// @f4 0x141e073b0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.h:68
namespace ns_hknpTyremarksWheel_dtor {
struct hknpTyremarksWheel;
struct hkMemoryAllocator;

class hknpTyremarkPoint;
struct hknpTyremarksWheel
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    hknpTyremarkPoint* m_tyremarkPoints_m_data; // +0x18
    int m_tyremarkPoints_m_size; // +0x20
    int m_tyremarkPoints_m_capacityAndFlags; // +0x24
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hknpTyremarksWheel_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hknpTyremarksWheel_dtor(hknpTyremarksWheel* apArg1)
{
    apArg1->m0 = hknpTyremarksWheel_vftable;
    int value = (&apArg1->m_tyremarkPoints_m_capacityAndFlags)[0];
    apArg1->m_tyremarkPoints_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_tyremarkPoints_m_data, (value & 0x3fffffff) * 0x20);
    }
    apArg1->m_tyremarkPoints_m_data = 0;
    apArg1->m_tyremarkPoints_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpTyremarksWheel_dtor

// @f4 0x141e07450  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.h:97
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpTyremarksInfo_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e074a0  Havok/physics/physics/extensions/vehicle/tyremarks/hknpTyremarksInfo.h:58
namespace ns_hknpTyremarksWheel_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpTyremarksWheel_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpTyremarksWheel_operator_delete

// @f4 0x141e074f0
namespace ns_hknpTyremarksInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpTyremarksInfo_dtor(void* self);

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
    hknpTyremarksInfo_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpTyremarksInfo_scalar_deleting_dtor

// @f4 0x141e07600  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpTyremarksWheel_clearAndDeallocate {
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

void hkArrayBase_hknpTyremarksWheel_clearAndDeallocate(ValueBuffer* buffer, hkMemoryAllocator* alloc)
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
}   // namespace ns_hkArrayBase_hknpTyremarksWheel_clearAndDeallocate

// @f4 0x141e07660  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpTyremarkPoint_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e07660)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hknpTyremarkPoint_clearAndDeallocate

// @f4 0x141e076e0  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141e076e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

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
}   // namespace ns_hkArray_hknpTyremarksWheel_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141e07740  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141e07740)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[4];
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
}   // namespace ns_hkArray_hknpTyremarkPoint_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142b11b60  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:59
extern unsigned char hknpTyremarkPointClass_Members[];
extern unsigned char hknpTyremarkPointClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarkPointClass()
{
    hkClass_ctor(hknpTyremarkPointClass, "hknpTyremarkPoint", 0, 32, 0, 0, 0, 0, hknpTyremarkPointClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142b11bc0  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:115
namespace ns_init_hknpTyremarksInfoClass {
extern unsigned char hknpTyremarksInfoClass_Members[];
extern unsigned char hknpTyremarksInfoClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarksInfoClass()
{
    hkClass_ctor(hknpTyremarksInfoClass, "hknpTyremarksInfo", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hknpTyremarksInfoClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpTyremarksInfoClass

// @f4 0x142b11c30  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:157
extern uint64_t hknpTyremarksInfoTypeInfo_m_size;
extern const char* hknpTyremarksInfoTypeInfo;
extern void* hknpTyremarksInfoTypeInfo_m_vtable;
extern const char* hknpTyremarksInfoTypeInfo_m_scopedName;
extern void (*hknpTyremarksInfoTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpTyremarksInfoTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehknpTyremarksInfo();
void finishLoadedObjecthknpTyremarksInfo();
void cleanupLoadedObjecthknpTyremarksInfo();

// Fills a global class descriptor record.
void init_hknpTyremarksInfoTypeInfo()
{
    void* parent = getVtablehknpTyremarksInfo();
    hknpTyremarksInfoTypeInfo_m_size = 0x28;
    hknpTyremarksInfoTypeInfo = "hknpTyremarksInfo";
    hknpTyremarksInfoTypeInfo_m_scopedName = "!hknpTyremarksInfo";
    hknpTyremarksInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpTyremarksInfo;
    hknpTyremarksInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpTyremarksInfo;
    hknpTyremarksInfoTypeInfo_m_vtable = parent;
}

// @f4 0x142b11c90  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:184
namespace ns_init_hknpTyremarksWheelClass {
extern unsigned char hknpTyremarksWheelClass_Members[];
extern unsigned char hknpTyremarksWheelClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpTyremarksWheelClass()
{
    hkClass_ctor(hknpTyremarksWheelClass, "hknpTyremarksWheel", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hknpTyremarksWheelClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpTyremarksWheelClass

// @f4 0x142b11d00  Havok/physics/physics/classes/reflections/hknpTyremarksInfoReflection.cpp:226
extern uint64_t hknpTyremarksWheelTypeInfo_m_size;
extern const char* hknpTyremarksWheelTypeInfo;
extern void* hknpTyremarksWheelTypeInfo_m_vtable;
extern const char* hknpTyremarksWheelTypeInfo_m_scopedName;
extern void (*hknpTyremarksWheelTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpTyremarksWheelTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehknpTyremarksWheel();
void finishLoadedObjecthknpTyremarksWheel();
void cleanupLoadedObjecthknpTyremarksWheel();

// Fills a global class descriptor record.
void init_hknpTyremarksWheelTypeInfo()
{
    void* parent = getVtablehknpTyremarksWheel();
    hknpTyremarksWheelTypeInfo_m_size = 0x28;
    hknpTyremarksWheelTypeInfo = "hknpTyremarksWheel";
    hknpTyremarksWheelTypeInfo_m_scopedName = "!hknpTyremarksWheel";
    hknpTyremarksWheelTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpTyremarksWheel;
    hknpTyremarksWheelTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpTyremarksWheel;
    hknpTyremarksWheelTypeInfo_m_vtable = parent;
}
