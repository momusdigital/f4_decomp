// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultVelocityDamperReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141e09690  Havok/physics/physics/classes/reflections/hknpVehicleDefaultVelocityDamperReflection.cpp:69
namespace ns_finishLoadedObjecthknpVehicleDefaultVelocityDamper {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpVehicleDefaultVelocityDamper_vftable;

void finishLoadedObjecthknpVehicleDefaultVelocityDamper(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultVelocityDamper_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDefaultVelocityDamper

// @f4 0x141e096b0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultVelocityDamperReflection.cpp:75
namespace ns_cleanupLoadedObjecthknpVehicleDefaultVelocityDamper {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpVehicleDefaultVelocityDamper;

struct hknpVehicleDefaultVelocityDamper
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultVelocityDamper(hknpVehicleDefaultVelocityDamper* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultVelocityDamper

// @f4 0x141e096c0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultVelocityDamperReflection.cpp:79
namespace ns_getVtablehknpVehicleDefaultVelocityDamper {
extern unsigned char hknpVehicleDefaultVelocityDamper_vftable[];

void* getVtablehknpVehicleDefaultVelocityDamper()
{
    return hknpVehicleDefaultVelocityDamper_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultVelocityDamper

// @f4 0x141e096d0  Havok/physics/physics/extensions/vehicle/velocitydamper/default/hknpVehicleDefaultVelocityDamper.h:29
namespace ns_hknpVehicleDefaultVelocityDamper_ctor_hkFinishLoadedObjectFlag {
struct hknpVehicleDefaultVelocityDamper;

struct hknpVehicleDefaultVelocityDamper
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultVelocityDamper_vftable[];

hknpVehicleDefaultVelocityDamper* hknpVehicleDefaultVelocityDamper_ctor(hknpVehicleDefaultVelocityDamper* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultVelocityDamper_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultVelocityDamper_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e096e0  Havok/physics/physics/extensions/vehicle/velocitydamper/hknpVehicleVelocityDamper.h:25
namespace ns_hknpVehicleVelocityDamper_ctor_hkFinishLoadedObjectFlag {
struct hknpVehicleVelocityDamper;

struct hknpVehicleVelocityDamper
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleVelocityDamper_vftable[];

hknpVehicleVelocityDamper* hknpVehicleVelocityDamper_ctor_hkFinishLoadedObjectFlag(hknpVehicleVelocityDamper* apArg1)
{
    apArg1->m0 = hknpVehicleVelocityDamper_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleVelocityDamper_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e096f0
namespace ns_hknpVehicleDefaultVelocityDamper_dtor {
struct hknpVehicleDefaultVelocityDamper;

struct hknpVehicleDefaultVelocityDamper
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDefaultVelocityDamper_dtor(hknpVehicleDefaultVelocityDamper* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDefaultVelocityDamper_dtor

// @f4 0x141e09700
namespace ns_hknpVehicleVelocityDamper_dtor {
struct hknpVehicleVelocityDamper;

struct hknpVehicleVelocityDamper
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleVelocityDamper_dtor(hknpVehicleVelocityDamper* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleVelocityDamper_dtor

// @f4 0x141e09710  Havok/physics/physics/extensions/vehicle/velocitydamper/default/hknpVehicleDefaultVelocityDamper.h:22
// src: PC_PDB_2019 0x141e09710
class hknpVehicleDefaultVelocityDamper {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDefaultVelocityDamper::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141e09720  Havok/physics/physics/extensions/vehicle/velocitydamper/default/hknpVehicleDefaultVelocityDamper.h:22
namespace ns_hknpVehicleDefaultVelocityDamper_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleDefaultVelocityDamper_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpVehicleDefaultVelocityDamper_operator_delete

// @f4 0x141e09770  Havok/physics/physics/extensions/vehicle/velocitydamper/hknpVehicleVelocityDamper.h:22
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleVelocityDamper_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e097c0
namespace ns_hknpVehicleDefaultVelocityDamper_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleDefaultVelocityDamper_scalar_deleting_dtor

// @f4 0x141e09820
namespace ns_hknpVehicleVelocityDamper_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleVelocityDamper_scalar_deleting_dtor

// @f4 0x142b12ac0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultVelocityDamperReflection.cpp:59
extern unsigned char hknpVehicleDefaultVelocityDamperClass_Members[];
extern unsigned char hknpVehicleVelocityDamperClass[];
extern unsigned char hknpVehicleDefaultVelocityDamperClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultVelocityDamperClass()
{
    hkClass_ctor(hknpVehicleDefaultVelocityDamperClass, "hknpVehicleDefaultVelocityDamper", hknpVehicleVelocityDamperClass, 32, 0, 0, 0, 0, hknpVehicleDefaultVelocityDamperClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142b12b30  Havok/physics/physics/classes/reflections/hknpVehicleDefaultVelocityDamperReflection.cpp:101
namespace ns_init_hknpVehicleDefaultVelocityDamperTypeInfo {
extern const char* hknpVehicleDefaultVelocityDamperTypeInfo;
extern const char* hknpVehicleDefaultVelocityDamperTypeInfo_m_scopedName;
extern void* hknpVehicleDefaultVelocityDamperTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpVehicleDefaultVelocityDamperTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpVehicleDefaultVelocityDamperTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleDefaultVelocityDamperTypeInfo_m_size;
void* getVtablehknpVehicleDefaultVelocityDamper();
void finishLoadedObjecthknpVehicleDefaultVelocityDamper(void* apObject);
void cleanupLoadedObjecthknpVehicleDefaultVelocityDamper(void* apObject);

void init_hknpVehicleDefaultVelocityDamperTypeInfo()
{
	void* pType = getVtablehknpVehicleDefaultVelocityDamper();
	hknpVehicleDefaultVelocityDamperTypeInfo = "hknpVehicleDefaultVelocityDamper";
	hknpVehicleDefaultVelocityDamperTypeInfo_m_scopedName = "!hknpVehicleDefaultVelocityDamper";
	hknpVehicleDefaultVelocityDamperTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultVelocityDamper;
	hknpVehicleDefaultVelocityDamperTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultVelocityDamper;
	hknpVehicleDefaultVelocityDamperTypeInfo_m_vtable = pType;
	hknpVehicleDefaultVelocityDamperTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpVehicleDefaultVelocityDamperTypeInfo
