// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultSteeringReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "types/hkBool.h"

// @f4 0x141e08900  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSteeringReflection.cpp:72
namespace ns_finishLoadedObjecthknpVehicleDefaultSteering {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpVehicleDefaultSteering_vftable;

void finishLoadedObjecthknpVehicleDefaultSteering(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultSteering_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDefaultSteering

// @f4 0x141e08920  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSteeringReflection.cpp:78
namespace ns_cleanupLoadedObjecthknpVehicleDefaultSteering {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpVehicleDefaultSteering;

struct hknpVehicleDefaultSteering
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultSteering(hknpVehicleDefaultSteering* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultSteering

// @f4 0x141e08930  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSteeringReflection.cpp:82
namespace ns_getVtablehknpVehicleDefaultSteering {
extern unsigned char hknpVehicleDefaultSteering_vftable[];

void* getVtablehknpVehicleDefaultSteering()
{
    return hknpVehicleDefaultSteering_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultSteering

// @f4 0x141e08940  Havok/physics/physics/extensions/vehicle/steering/default/hknpVehicleDefaultSteering.h:38
namespace ns_hknpVehicleDefaultSteering_ctor {
struct hknpVehicleDefaultSteering;

struct hknpVehicleDefaultSteering
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultSteering_vftable[];

hknpVehicleDefaultSteering* hknpVehicleDefaultSteering_ctor(hknpVehicleDefaultSteering* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultSteering_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultSteering_ctor

// @f4 0x141e08950  Havok/physics/physics/extensions/vehicle/steering/hknpVehicleSteering.h:45
struct hknpVehicleSteering;

struct hknpVehicleSteering
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleSteering_vftable[];

hknpVehicleSteering* hknpVehicleSteering_ctor(hknpVehicleSteering* apArg1)
{
    apArg1->m0 = hknpVehicleSteering_vftable;
    return apArg1;
}

// @f4 0x141e08960
namespace ns_hknpVehicleDefaultSteering_dtor {
struct hknpVehicleDefaultSteering;
struct hkMemoryAllocator;

struct hknpVehicleDefaultSteering
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    hkBool* m_doesWheelSteer_m_data; // +0x18
    int m_doesWheelSteer_m_size; // +0x20
    int m_doesWheelSteer_m_capacityAndFlags; // +0x24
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
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hknpVehicleDefaultSteering_dtor(hknpVehicleDefaultSteering* apArg1)
{
    int value = apArg1->m_doesWheelSteer_m_capacityAndFlags;
    apArg1->m_doesWheelSteer_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_doesWheelSteer_m_data, value & 0x3fffffff);
    }
    apArg1->m_doesWheelSteer_m_data = 0;
    apArg1->m_doesWheelSteer_m_capacityAndFlags = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDefaultSteering_dtor

// @f4 0x141e089e0  Havok/physics/physics/extensions/vehicle/steering/default/hknpVehicleDefaultSteering.h:31
namespace ns_hknpVehicleDefaultSteering_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleDefaultSteering_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpVehicleDefaultSteering_operator_delete

// @f4 0x141e08a30  Havok/physics/physics/extensions/vehicle/steering/hknpVehicleSteering.h:41
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleSteering_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e08b20
namespace ns_hknpVehicleSteering_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleSteering_scalar_deleting_dtor

// @f4 0x142b12300  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSteeringReflection.cpp:62
extern unsigned char hknpVehicleDefaultSteeringClass_Members[];
extern unsigned char hknpVehicleDefaultSteeringClass[];
extern unsigned char hknpVehicleSteeringClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultSteeringClass()
{
    hkClass_ctor(hknpVehicleDefaultSteeringClass, "hknpVehicleDefaultSteering", hknpVehicleSteeringClass, 40, 0, 0, 0, 0, hknpVehicleDefaultSteeringClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b12370  Havok/physics/physics/classes/reflections/hknpVehicleDefaultSteeringReflection.cpp:104
namespace ns_init_hknpVehicleDefaultSteeringTypeInfo {
extern uint64_t hknpVehicleDefaultSteeringTypeInfo_m_size;
extern const char* hknpVehicleDefaultSteeringTypeInfo;
extern void* hknpVehicleDefaultSteeringTypeInfo_m_vtable;
extern const char* hknpVehicleDefaultSteeringTypeInfo_m_scopedName;
extern void (*hknpVehicleDefaultSteeringTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpVehicleDefaultSteeringTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehknpVehicleDefaultSteering();
void finishLoadedObjecthknpVehicleDefaultSteering();
void cleanupLoadedObjecthknpVehicleDefaultSteering();

// Fills a global class descriptor record.
void init_hknpVehicleDefaultSteeringTypeInfo()
{
    void* parent = getVtablehknpVehicleDefaultSteering();
    hknpVehicleDefaultSteeringTypeInfo_m_size = 0x28;
    hknpVehicleDefaultSteeringTypeInfo = "hknpVehicleDefaultSteering";
    hknpVehicleDefaultSteeringTypeInfo_m_scopedName = "!hknpVehicleDefaultSteering";
    hknpVehicleDefaultSteeringTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultSteering;
    hknpVehicleDefaultSteeringTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultSteering;
    hknpVehicleDefaultSteeringTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hknpVehicleDefaultSteeringTypeInfo
