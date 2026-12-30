// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultBrakeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141e082f0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultBrakeReflection.cpp:69
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpVehicleDefaultBrakeWheelBrakingProperties() {
}

// @f4 0x141e08300  Havok/physics/physics/classes/reflections/hknpVehicleDefaultBrakeReflection.cpp:118
extern uint8_t hknpVehicleDefaultBrake_vftable;

void finishLoadedObjecthknpVehicleDefaultBrake(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultBrake_vftable;
    }
}

// @f4 0x141e08320  Havok/physics/physics/classes/reflections/hknpVehicleDefaultBrakeReflection.cpp:124
namespace ns_cleanupLoadedObjecthknpVehicleDefaultBrake {
struct hknpVehicleDefaultBrake;

struct hknpVehicleDefaultBrake
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleDefaultBrake(hknpVehicleDefaultBrake* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultBrake

// @f4 0x141e08330  Havok/physics/physics/classes/reflections/hknpVehicleDefaultBrakeReflection.cpp:128
namespace ns_getVtablehknpVehicleDefaultBrake {
extern unsigned char hknpVehicleDefaultBrake_vftable[];

void* getVtablehknpVehicleDefaultBrake()
{
    return hknpVehicleDefaultBrake_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultBrake

// @f4 0x141e08340  Havok/common/base/container/array/hkArrayUtil.inl:66
// Empty stub: returns immediately without touching any state.
void hkArrayUtil_destruct_hknpVehicleDefaultBrake_WheelBrakingProperties() {
}

// @f4 0x141e08350  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_ctor_hknpVehicleDefaultBrake {
struct Obj
{
    void* hkArray_ctor_hknpVehicleDefaultBrake();
};

void* Obj::hkArray_ctor_hknpVehicleDefaultBrake()
{
    return this;
}
}   // namespace ns_hkArray_ctor_hknpVehicleDefaultBrake

// @f4 0x141e08360  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_hknpVehicleDefaultBrake_WheelBrakingProperties_ctor {
struct Obj
{
    void* hkArrayBase_hknpVehicleDefaultBrake_WheelBrakingProperties_ctor();
};

void* Obj::hkArrayBase_hknpVehicleDefaultBrake_WheelBrakingProperties_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hknpVehicleDefaultBrake_WheelBrakingProperties_ctor

// @f4 0x141e08370  Havok/physics/physics/extensions/vehicle/brake/hknpVehicleBrake.h:48
struct hknpVehicleBrake;

struct hknpVehicleBrake
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleBrake_vftable[];

hknpVehicleBrake* hknpVehicleBrake_ctor(hknpVehicleBrake* apArg1)
{
    apArg1->m0 = hknpVehicleBrake_vftable;
    return apArg1;
}

// @f4 0x141e08380  Havok/physics/physics/extensions/vehicle/brake/default/hknpVehicleDefaultBrake.h:53
namespace ns_hknpVehicleDefaultBrake_ctor {
struct hknpVehicleDefaultBrake;

struct hknpVehicleDefaultBrake
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultBrake_vftable[];

hknpVehicleDefaultBrake* hknpVehicleDefaultBrake_ctor(hknpVehicleDefaultBrake* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultBrake_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultBrake_ctor

// @f4 0x141e08390  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpVehicleDefaultBrake {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08390)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_dtor_hknpVehicleDefaultBrake

// @f4 0x141e08410
namespace ns_hknpVehicleDefaultBrake_dtor {
struct hknpVehicleDefaultBrake;
struct hkMemoryAllocator;

struct hknpVehicleDefaultBrake
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m_wheelBrakingProperties_m_data; // +0x10
    int m_wheelBrakingProperties_m_size; // +0x18
    int m_wheelBrakingProperties_m_capacityAndFlags; // +0x1c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hknpVehicleDefaultBrake_dtor(hknpVehicleDefaultBrake* apArg1)
{
    int value = apArg1->m_wheelBrakingProperties_m_capacityAndFlags;
    apArg1->m_wheelBrakingProperties_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_wheelBrakingProperties_m_data, ((value & 0x3fffffff) + (value & 0x3fffffff) * 2) * 4);
    }
    apArg1->m_wheelBrakingProperties_m_data = 0;
    apArg1->m_wheelBrakingProperties_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDefaultBrake_dtor

// @f4 0x141e08480  Havok/physics/physics/extensions/vehicle/brake/hknpVehicleBrake.h:44
namespace ns_hknpVehicleBrake_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleBrake_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpVehicleBrake_operator_delete

// @f4 0x141e084d0  Havok/physics/physics/extensions/vehicle/brake/default/hknpVehicleDefaultBrake.h:46
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleDefaultBrake_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e08520
namespace ns_hknpVehicleBrake_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleBrake_scalar_deleting_dtor

// @f4 0x141e08620  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleDefaultBrake {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* ptr, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* ptr, int numBytes);
};

namespace hknpVehicleDefaultBrake
{
struct WheelBrakingProperties;
}

template <class T> class hkArrayBase
{
public:
    T* m_data;                // 0x00
    int m_size;               // 0x08
    int m_capacityAndFlags;   // 0x0c

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x141e08620
template <>
void hkArrayBase<hknpVehicleDefaultBrake::WheelBrakingProperties>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if (m_capacityAndFlags >= 0)
    {
        alloc.bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 12);
    }
    m_data = nullptr;
    m_capacityAndFlags = (int)0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hknpVehicleDefaultBrake

// @f4 0x141e08680  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpVehicleDefaultBrake {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141e08680)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void blockFree() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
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
}   // namespace ns_hkArray_clearAndDeallocate_hknpVehicleDefaultBrake

// @f4 0x142b12100  Havok/physics/physics/classes/reflections/hknpVehicleDefaultBrakeReflection.cpp:108
namespace ns_init_hknpVehicleDefaultBrakeClass {
extern unsigned char hknpVehicleDefaultBrakeClass_Members[];
extern unsigned char hknpVehicleBrakeClass[];
extern unsigned char hknpVehicleDefaultBrakeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultBrakeClass()
{
    hkClass_ctor(hknpVehicleDefaultBrakeClass, "hknpVehicleDefaultBrake", hknpVehicleBrakeClass, 40, 0, 0, 0, 0, hknpVehicleDefaultBrakeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpVehicleDefaultBrakeClass

// @f4 0x142b12170  Havok/physics/physics/classes/reflections/hknpVehicleDefaultBrakeReflection.cpp:150
namespace ns_init_hknpVehicleDefaultBrakeTypeInfo {
// Reflection type info record of the Havok brake class.
struct hkTypeInfo
{
    const char* m_typeName;
    const char* m_scopedName;
    void (*m_finishLoadedObjectFunction)(void*, int);
    void (*m_cleanupLoadedObjectFunction)(void*);
    const void* m_vtable;
    unsigned __int64 m_size;
};

extern hkTypeInfo hknpVehicleDefaultBrakeTypeInfo;
extern const char str_hknpVehicleDefaultBrake[];  // "hknpVehicleDefaultBrake"
extern const char str_hknpVehicleDefaultBrake_2[];  // "!hknpVehicleDefaultBrake"

void** getVtablehknpVehicleDefaultBrake();          // getVtablehknpVehicleDefaultBrake
void finishLoadedObjecthknpVehicleDefaultBrake(void*, int);  // finishLoadedObjecthknpVehicleDefaultBrake
void cleanupLoadedObjecthknpVehicleDefaultBrake(void*);       // cleanupLoadedObjecthknpVehicleDefaultBrake

// dynamic initializer for 'hknpVehicleDefaultBrakeTypeInfo'  // src: PDB 1.10.155
void init_hknpVehicleDefaultBrakeTypeInfo()
{
    void** vtable = getVtablehknpVehicleDefaultBrake();
    hknpVehicleDefaultBrakeTypeInfo.m_typeName = str_hknpVehicleDefaultBrake;
    hknpVehicleDefaultBrakeTypeInfo.m_size = 40;  // sizeof(hknpVehicleDefaultBrake)
    hknpVehicleDefaultBrakeTypeInfo.m_scopedName = str_hknpVehicleDefaultBrake_2;
    hknpVehicleDefaultBrakeTypeInfo.m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultBrake;
    hknpVehicleDefaultBrakeTypeInfo.m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultBrake;
    hknpVehicleDefaultBrakeTypeInfo.m_vtable = vtable;
}
}   // namespace ns_init_hknpVehicleDefaultBrakeTypeInfo

// @f4 0x142b121d0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultBrakeReflection.cpp:59
extern unsigned char hknpVehicleDefaultBrake_WheelBrakingPropertiesClass_Members[];
extern unsigned char hknpVehicleDefaultBrakeWheelBrakingPropertiesClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultBrakeWheelBrakingPropertiesClass()
{
    hkClass_ctor(hknpVehicleDefaultBrakeWheelBrakingPropertiesClass, "hknpVehicleDefaultBrakeWheelBrakingProperties", 0, 12, 0, 0, 0, 0, hknpVehicleDefaultBrake_WheelBrakingPropertiesClass_Members, 3, 0, 0, 0, 0);
}
