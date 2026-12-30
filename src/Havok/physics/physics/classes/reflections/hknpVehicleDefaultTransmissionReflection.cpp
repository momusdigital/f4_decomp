// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultTransmissionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"
#include "havok_base.h"

// @f4 0x141e09400  Havok/physics/physics/classes/reflections/hknpVehicleDefaultTransmissionReflection.cpp:73
namespace ns_finishLoadedObjecthknpVehicleDefaultTransmission {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpVehicleDefaultTransmission_vftable;

void finishLoadedObjecthknpVehicleDefaultTransmission(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultTransmission_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDefaultTransmission

// @f4 0x141e09420  Havok/physics/physics/classes/reflections/hknpVehicleDefaultTransmissionReflection.cpp:79
namespace ns_cleanupLoadedObjecthknpVehicleDefaultTransmission {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpVehicleDefaultTransmission;

struct hknpVehicleDefaultTransmission
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultTransmission(hknpVehicleDefaultTransmission* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultTransmission

// @f4 0x141e09430  Havok/physics/physics/classes/reflections/hknpVehicleDefaultTransmissionReflection.cpp:83
namespace ns_getVtablehknpVehicleDefaultTransmission {
extern unsigned char hknpVehicleDefaultTransmission_vftable[];

void* getVtablehknpVehicleDefaultTransmission()
{
    return hknpVehicleDefaultTransmission_vftable;
}
}   // namespace ns_getVtablehknpVehicleDefaultTransmission

// @f4 0x141e09440  Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission.h:30
namespace ns_hknpVehicleDefaultTransmission_ctor {
struct hknpVehicleDefaultTransmission;

struct hknpVehicleDefaultTransmission
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultTransmission_vftable[];

hknpVehicleDefaultTransmission* hknpVehicleDefaultTransmission_ctor(hknpVehicleDefaultTransmission* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultTransmission_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultTransmission_ctor

// @f4 0x141e09450  Havok/physics/physics/extensions/vehicle/transmission/hknpVehicleTransmission.h:62
struct hknpVehicleTransmission;

struct hknpVehicleTransmission
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleTransmission_vftable[];

hknpVehicleTransmission* hknpVehicleTransmission_ctor_hkFinishLoadedObjectFlag(hknpVehicleTransmission* apArg1)
{
    apArg1->m0 = hknpVehicleTransmission_vftable;
    return apArg1;
}

// @f4 0x141e09460
namespace ns_hknpVehicleDefaultTransmission_dtor {
extern char hkContainerHeapAllocator_s_alloc[];
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    hkBaseObject() {}
};
struct hkArrayRaw { void* data; int size; int capAndFlags; };
struct hknpVehicleDefaultTransmission {
    void* vt; int ref; int pad; char pad2[0x18];
    hkArrayRaw m_gearsRatio;
    hkArrayRaw m_wheelsTorqueRatio;
};
static void hkArrayClear(hkArrayRaw& a, int elemSize)
{
    a.size = 0;
    if (a.capAndFlags >= 0)
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(a.data, (a.capAndFlags & 0x3fffffff) * elemSize);
    a.data = 0;
    a.capAndFlags = 0x80000000;
}
void hknpVehicleDefaultTransmission_dtor(hknpVehicleDefaultTransmission* self)
{
    hkArrayClear(self->m_wheelsTorqueRatio, 4);
    hkArrayClear(self->m_gearsRatio, 4);
    new (self) hkBaseObject();
}
}   // namespace ns_hknpVehicleDefaultTransmission_dtor

// @f4 0x141e09520  Havok/physics/physics/extensions/vehicle/transmission/default/hknpVehicleDefaultTransmission.h:22
namespace ns_hknpVehicleDefaultTransmission_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleDefaultTransmission_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpVehicleDefaultTransmission_operator_delete

// @f4 0x141e09570  Havok/physics/physics/extensions/vehicle/transmission/hknpVehicleTransmission.h:58
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleTransmission_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e095c0
namespace ns_hknpVehicleDefaultTransmission_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpVehicleDefaultTransmission_dtor(void* self);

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
    hknpVehicleDefaultTransmission_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpVehicleDefaultTransmission_scalar_deleting_dtor

// @f4 0x141e09620
namespace ns_hknpVehicleTransmission_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleTransmission_scalar_deleting_dtor

// @f4 0x142b129f0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultTransmissionReflection.cpp:63
extern unsigned char hknpVehicleDefaultTransmissionClass_Members[];
extern unsigned char hknpVehicleTransmissionClass[];
extern unsigned char hknpVehicleDefaultTransmissionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultTransmissionClass()
{
    hkClass_ctor(hknpVehicleDefaultTransmissionClass, "hknpVehicleDefaultTransmission", hknpVehicleTransmissionClass, 72, 0, 0, 0, 0, hknpVehicleDefaultTransmissionClass_Members, 7, 0, 0, 0, 0);
}

// @f4 0x142b12a60  Havok/physics/physics/classes/reflections/hknpVehicleDefaultTransmissionReflection.cpp:105
namespace ns_init_hknpVehicleDefaultTransmissionTypeInfo {
extern const void* hknpVehicleDefaultTransmissionTypeInfo;
extern const void* hknpVehicleDefaultTransmissionTypeInfo_m_scopedName;
extern void (*hknpVehicleDefaultTransmissionTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpVehicleDefaultTransmissionTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpVehicleDefaultTransmissionTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleDefaultTransmissionTypeInfo_m_size;
extern char str_hknpVehicleDefaultTransmission[];
extern char str_hknpVehicleDefaultTransmission_2[];
void* getVtablehknpVehicleDefaultTransmission();
void finishLoadedObjecthknpVehicleDefaultTransmission();
void cleanupLoadedObjecthknpVehicleDefaultTransmission();

void init_hknpVehicleDefaultTransmissionTypeInfo()
{
	void* pResult = getVtablehknpVehicleDefaultTransmission();
	hknpVehicleDefaultTransmissionTypeInfo = str_hknpVehicleDefaultTransmission;
	hknpVehicleDefaultTransmissionTypeInfo_m_scopedName = str_hknpVehicleDefaultTransmission_2;
	hknpVehicleDefaultTransmissionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultTransmission;
	hknpVehicleDefaultTransmissionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultTransmission;
	hknpVehicleDefaultTransmissionTypeInfo_m_vtable = pResult;
	hknpVehicleDefaultTransmissionTypeInfo_m_size = 0x48;
}
}   // namespace ns_init_hknpVehicleDefaultTransmissionTypeInfo
