// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultAerodynamicsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141e07ce0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAerodynamicsReflection.cpp:71
namespace ns_finishLoadedObjecthknpVehicleDefaultAerodynamics {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpVehicleDefaultAerodynamics_vftable;

void finishLoadedObjecthknpVehicleDefaultAerodynamics(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultAerodynamics_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDefaultAerodynamics

// @f4 0x141e07d00  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAerodynamicsReflection.cpp:77
namespace ns_cleanupLoadedObjecthknpVehicleDefaultAerodynamics {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpVehicleDefaultAerodynamics;

struct hknpVehicleDefaultAerodynamics
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultAerodynamics(hknpVehicleDefaultAerodynamics* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultAerodynamics

// @f4 0x141e07d10  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAerodynamicsReflection.cpp:81
namespace ns_getVtablehknpVehicleDefaultAerodynamics {
extern unsigned char hknpVehicleDefaultAerodynamics_vftable[];

void* getVtablehknpVehicleDefaultAerodynamics()
{
    return hknpVehicleDefaultAerodynamics_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultAerodynamics

// @f4 0x141e07d20  Havok/physics/physics/extensions/vehicle/aerodynamics/hknpVehicleAerodynamics.h:41
namespace ns_hknpVehicleAerodynamics_ctor_hkFinishLoadedObjectFlag {
struct hknpVehicleAerodynamics;

struct hknpVehicleAerodynamics
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleAerodynamics_vftable[];

hknpVehicleAerodynamics* hknpVehicleAerodynamics_ctor_hkFinishLoadedObjectFlag(hknpVehicleAerodynamics* apArg1)
{
    apArg1->m0 = hknpVehicleAerodynamics_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleAerodynamics_ctor_hkFinishLoadedObjectFlag

// @f4 0x141e07d30  Havok/physics/physics/extensions/vehicle/aerodynamics/default/hknpVehicleDefaultAerodynamics.h:31
namespace ns_hknpVehicleDefaultAerodynamics_ctor {
struct hknpVehicleDefaultAerodynamics;

struct hknpVehicleDefaultAerodynamics
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultAerodynamics_vftable[];

hknpVehicleDefaultAerodynamics* hknpVehicleDefaultAerodynamics_ctor(hknpVehicleDefaultAerodynamics* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultAerodynamics_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultAerodynamics_ctor

// @f4 0x141e07d40
namespace ns_hknpVehicleAerodynamics_dtor {
struct hknpVehicleAerodynamics;

struct hknpVehicleAerodynamics
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleAerodynamics_dtor(hknpVehicleAerodynamics* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleAerodynamics_dtor

// @f4 0x141e07d50
namespace ns_hknpVehicleDefaultAerodynamics_dtor {
struct hknpVehicleDefaultAerodynamics;

struct hknpVehicleDefaultAerodynamics
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDefaultAerodynamics_dtor(hknpVehicleDefaultAerodynamics* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDefaultAerodynamics_dtor

// @f4 0x141e07d60  Havok/physics/physics/extensions/vehicle/aerodynamics/default/hknpVehicleDefaultAerodynamics.h:24
// src: PC_PDB_2019 0x141e07d60
class hknpVehicleDefaultAerodynamics {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDefaultAerodynamics::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141e07d70  Havok/physics/physics/extensions/vehicle/aerodynamics/hknpVehicleAerodynamics.h:37
namespace ns_hknpVehicleAerodynamics_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleAerodynamics_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpVehicleAerodynamics_operator_delete

// @f4 0x141e07dc0  Havok/physics/physics/extensions/vehicle/aerodynamics/default/hknpVehicleDefaultAerodynamics.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleDefaultAerodynamics_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e07e10
namespace ns_hknpVehicleAerodynamics_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleAerodynamics_scalar_deleting_dtor

// @f4 0x141e07e70
namespace ns_hknpVehicleDefaultAerodynamics_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleDefaultAerodynamics_scalar_deleting_dtor

// @f4 0x142b11e90  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAerodynamicsReflection.cpp:61
extern unsigned char hknpVehicleDefaultAerodynamicsClass_Members[];
extern unsigned char hknpVehicleAerodynamicsClass[];
extern unsigned char hknpVehicleDefaultAerodynamicsClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultAerodynamicsClass()
{
    hkClass_ctor(hknpVehicleDefaultAerodynamicsClass, "hknpVehicleDefaultAerodynamics", hknpVehicleAerodynamicsClass, 48, 0, 0, 0, 0, hknpVehicleDefaultAerodynamicsClass_Members, 5, 0, 0, 0, 0);
}

// @f4 0x142b11f00  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAerodynamicsReflection.cpp:103
namespace ns_init_hknpVehicleDefaultAerodynamicsTypeInfo {
extern const char str_hknpVehicleDefaultAerodynamics[];  // "hknpVehicleDefaultAerodynamics"
extern const char str_hknpVehicleDefaultAerodynamics_2[];  // "!hknpVehicleDefaultAerodynamics"
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo;
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_m_scopedName;
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_m_finishLoadedObjectFunction;
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_m_cleanupLoadedObjectFunction;
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleDefaultAerodynamicsTypeInfo_m_size;

extern void *getVtablehknpVehicleDefaultAerodynamics(void);
extern void finishLoadedObjecthknpVehicleDefaultAerodynamics(void *obj, int size);
extern void cleanupLoadedObjecthknpVehicleDefaultAerodynamics(void *obj);

void *init_hknpVehicleDefaultAerodynamicsTypeInfo(void)
{
  void *vtable = getVtablehknpVehicleDefaultAerodynamics();
  hknpVehicleDefaultAerodynamicsTypeInfo_m_size = 0x30;
  hknpVehicleDefaultAerodynamicsTypeInfo = (unsigned __int64)str_hknpVehicleDefaultAerodynamics;
  hknpVehicleDefaultAerodynamicsTypeInfo_m_vtable = (unsigned __int64)vtable;
  hknpVehicleDefaultAerodynamicsTypeInfo_m_scopedName = (unsigned __int64)str_hknpVehicleDefaultAerodynamics_2;
  hknpVehicleDefaultAerodynamicsTypeInfo_m_finishLoadedObjectFunction = (unsigned __int64)finishLoadedObjecthknpVehicleDefaultAerodynamics;
  hknpVehicleDefaultAerodynamicsTypeInfo_m_cleanupLoadedObjectFunction = (unsigned __int64)cleanupLoadedObjecthknpVehicleDefaultAerodynamics;
  return vtable;
}
}   // namespace ns_init_hknpVehicleDefaultAerodynamicsTypeInfo
