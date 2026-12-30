// Functions of Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141e07ef0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection.cpp:70
namespace ns_finishLoadedObjecthknpVehicleDefaultAnalogDriverInput {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hknpVehicleDefaultAnalogDriverInput_vftable;

void finishLoadedObjecthknpVehicleDefaultAnalogDriverInput(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDefaultAnalogDriverInput_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDefaultAnalogDriverInput

// @f4 0x141e07f10  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection.cpp:76
namespace ns_cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hknpVehicleDefaultAnalogDriverInput;

struct hknpVehicleDefaultAnalogDriverInput
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput(hknpVehicleDefaultAnalogDriverInput* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput

// @f4 0x141e07f20  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection.cpp:80
extern unsigned char hknpVehicleDefaultAnalogDriverInput_vftable[];

void* getVtablehknpVehicleDefaultAnalogDriverInput()
{
    return hknpVehicleDefaultAnalogDriverInput_vftable;
}

// @f4 0x141e07f30  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection.cpp:142
namespace ns_finishLoadedObjecthknpVehicleDriverInputAnalogStatus {
extern uint8_t hknpVehicleDriverInputAnalogStatus_vftable;

void finishLoadedObjecthknpVehicleDriverInputAnalogStatus(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hknpVehicleDriverInputAnalogStatus_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthknpVehicleDriverInputAnalogStatus

// @f4 0x141e07f50  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection.cpp:148
namespace ns_cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus {
struct hknpVehicleDriverInputAnalogStatus;

struct hknpVehicleDriverInputAnalogStatus
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus(hknpVehicleDriverInputAnalogStatus* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus

// @f4 0x141e07f60  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection.cpp:152
extern unsigned char hknpVehicleDriverInputAnalogStatus_vftable[];

void* getVtablehknpVehicleDriverInputAnalogStatus()
{
    return hknpVehicleDriverInputAnalogStatus_vftable;
}

// @f4 0x141e07f70  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.h:78
namespace ns_hknpVehicleDefaultAnalogDriverInput_ctor {
struct hknpVehicleDefaultAnalogDriverInput;

struct hknpVehicleDefaultAnalogDriverInput
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDefaultAnalogDriverInput_vftable[];

hknpVehicleDefaultAnalogDriverInput* hknpVehicleDefaultAnalogDriverInput_ctor(hknpVehicleDefaultAnalogDriverInput* apArg1)
{
    apArg1->m0 = hknpVehicleDefaultAnalogDriverInput_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_ctor

// @f4 0x141e07f80  Havok/physics/physics/extensions/vehicle/driverinput/hknpVehicleDriverInput.h:85
namespace ns_hknpVehicleDriverInput_ctor {
struct hknpVehicleDriverInput;

struct hknpVehicleDriverInput
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDriverInput_vftable[];

hknpVehicleDriverInput* hknpVehicleDriverInput_ctor(hknpVehicleDriverInput* apArg1)
{
    apArg1->m0 = hknpVehicleDriverInput_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDriverInput_ctor

// @f4 0x141e07f90  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.h:42
namespace ns_hknpVehicleDriverInputAnalogStatus_ctor {
struct hknpVehicleDriverInputAnalogStatus;

struct hknpVehicleDriverInputAnalogStatus
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDriverInputAnalogStatus_vftable[];

hknpVehicleDriverInputAnalogStatus* hknpVehicleDriverInputAnalogStatus_ctor(hknpVehicleDriverInputAnalogStatus* apArg1)
{
    apArg1->m0 = hknpVehicleDriverInputAnalogStatus_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDriverInputAnalogStatus_ctor

// @f4 0x141e07fa0  Havok/physics/physics/extensions/vehicle/driverinput/hknpVehicleDriverInput.h:29
namespace ns_hknpVehicleDriverInputStatus_ctor {
struct hknpVehicleDriverInputStatus;

struct hknpVehicleDriverInputStatus
{
    void* m0; // +0x0
};

extern unsigned char hknpVehicleDriverInputStatus_vftable[];

hknpVehicleDriverInputStatus* hknpVehicleDriverInputStatus_ctor(hknpVehicleDriverInputStatus* apArg1)
{
    apArg1->m0 = hknpVehicleDriverInputStatus_vftable;
    return apArg1;
}
}   // namespace ns_hknpVehicleDriverInputStatus_ctor

// @f4 0x141e07fb0
namespace ns_hknpVehicleDefaultAnalogDriverInput_dtor {
struct hknpVehicleDefaultAnalogDriverInput;

struct hknpVehicleDefaultAnalogDriverInput
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDefaultAnalogDriverInput_dtor(hknpVehicleDefaultAnalogDriverInput* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_dtor

// @f4 0x141e07fc0
namespace ns_hknpVehicleDriverInput_dtor {
struct hknpVehicleDriverInput;

struct hknpVehicleDriverInput
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDriverInput_dtor(hknpVehicleDriverInput* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDriverInput_dtor

// @f4 0x141e07fd0  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.h:45
namespace ns_hknpVehicleDriverInputAnalogStatus_dtor {
struct hknpVehicleDriverInputAnalogStatus;

struct hknpVehicleDriverInputAnalogStatus
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDriverInputAnalogStatus_dtor(hknpVehicleDriverInputAnalogStatus* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDriverInputAnalogStatus_dtor

// @f4 0x141e07fe0  Havok/physics/physics/extensions/vehicle/driverinput/hknpVehicleDriverInput.h:31
namespace ns_hknpVehicleDriverInputStatus_dtor {
struct hknpVehicleDriverInputStatus;

struct hknpVehicleDriverInputStatus
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleDriverInputStatus_dtor(hknpVehicleDriverInputStatus* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleDriverInputStatus_dtor

// @f4 0x141e07ff0  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.h:71
// src: PC_PDB_2019 0x141e07ff0
class hknpVehicleDriverInputAnalogStatus {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpVehicleDriverInputAnalogStatus::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141e08000  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.h:37
void* hknpVehicleDriverInputAnalogStatus_operator_new_hknpVehicleDefaultAnalogDriverInputRefle(__int64, void* p)
{
    return p;
}

// @f4 0x141e08010  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.h:71
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleDefaultAnalogDriverInput_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e08060  Havok/physics/physics/extensions/vehicle/driverinput/hknpVehicleDriverInput.h:80
namespace ns_hknpVehicleDriverInput_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleDriverInput_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpVehicleDriverInput_operator_delete

// @f4 0x141e080b0  Havok/physics/physics/extensions/vehicle/driverinput/default/hknpVehicleDefaultAnalogDriverInput.h:37
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleDriverInputAnalogStatus_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141e08100  Havok/physics/physics/extensions/vehicle/driverinput/hknpVehicleDriverInput.h:24
namespace ns_hknpVehicleDriverInputStatus_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hknpVehicleDriverInputStatus_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hknpVehicleDriverInputStatus_operator_delete

// @f4 0x141e08150
namespace ns_hknpVehicleDefaultAnalogDriverInput_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleDefaultAnalogDriverInput_scalar_deleting_dtor

// @f4 0x141e081b0
namespace ns_hknpVehicleDriverInput_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleDriverInput_scalar_deleting_dtor

// @f4 0x141e08210
namespace ns_hknpVehicleDriverInputAnalogStatus_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleDriverInputAnalogStatus_scalar_deleting_dtor

// @f4 0x141e08270
namespace ns_hknpVehicleDriverInputStatus_scalar_deleting_dtor {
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
}   // namespace ns_hknpVehicleDriverInputStatus_scalar_deleting_dtor

// @f4 0x142b11f60  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection.cpp:60
extern unsigned char hknpVehicleDefaultAnalogDriverInputClass_Members[];
extern unsigned char hknpVehicleDriverInputClass[];
extern unsigned char hknpVehicleDefaultAnalogDriverInputClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDefaultAnalogDriverInputClass()
{
    hkClass_ctor(hknpVehicleDefaultAnalogDriverInputClass, "hknpVehicleDefaultAnalogDriverInput", hknpVehicleDriverInputClass, 32, 0, 0, 0, 0, hknpVehicleDefaultAnalogDriverInputClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b11fd0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection.cpp:102
namespace ns_init_hknpVehicleDefaultAnalogDriverInputTypeInfo {
extern const char* hknpVehicleDefaultAnalogDriverInputTypeInfo;
extern const char* hknpVehicleDefaultAnalogDriverInputTypeInfo_m_scopedName;
extern void* hknpVehicleDefaultAnalogDriverInputTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpVehicleDefaultAnalogDriverInputTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpVehicleDefaultAnalogDriverInputTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleDefaultAnalogDriverInputTypeInfo_m_size;
void* getVtablehknpVehicleDefaultAnalogDriverInput();
void finishLoadedObjecthknpVehicleDefaultAnalogDriverInput(void* apObject);
void cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput(void* apObject);

void init_hknpVehicleDefaultAnalogDriverInputTypeInfo()
{
	void* pType = getVtablehknpVehicleDefaultAnalogDriverInput();
	hknpVehicleDefaultAnalogDriverInputTypeInfo = "hknpVehicleDefaultAnalogDriverInput";
	hknpVehicleDefaultAnalogDriverInputTypeInfo_m_scopedName = "!hknpVehicleDefaultAnalogDriverInput";
	hknpVehicleDefaultAnalogDriverInputTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDefaultAnalogDriverInput;
	hknpVehicleDefaultAnalogDriverInputTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDefaultAnalogDriverInput;
	hknpVehicleDefaultAnalogDriverInputTypeInfo_m_vtable = pType;
	hknpVehicleDefaultAnalogDriverInputTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpVehicleDefaultAnalogDriverInputTypeInfo

// @f4 0x142b12030  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection.cpp:132
extern unsigned char hknpVehicleDriverInputAnalogStatusClass_Members[];
extern unsigned char hknpVehicleDriverInputStatusClass[];
extern unsigned char hknpVehicleDriverInputAnalogStatusClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpVehicleDriverInputAnalogStatusClass()
{
    hkClass_ctor(hknpVehicleDriverInputAnalogStatusClass, "hknpVehicleDriverInputAnalogStatus", hknpVehicleDriverInputStatusClass, 32, 0, 0, 0, 0, hknpVehicleDriverInputAnalogStatusClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142b120a0  Havok/physics/physics/classes/reflections/hknpVehicleDefaultAnalogDriverInputReflection.cpp:174
namespace ns_init_hknpVehicleDriverInputAnalogStatusTypeInfo {
extern const char* hknpVehicleDriverInputAnalogStatusTypeInfo;
extern const char* hknpVehicleDriverInputAnalogStatusTypeInfo_m_scopedName;
extern void* hknpVehicleDriverInputAnalogStatusTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpVehicleDriverInputAnalogStatusTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpVehicleDriverInputAnalogStatusTypeInfo_m_vtable;
extern unsigned __int64 hknpVehicleDriverInputAnalogStatusTypeInfo_m_size;
void* getVtablehknpVehicleDriverInputAnalogStatus();
void finishLoadedObjecthknpVehicleDriverInputAnalogStatus(void* apObject);
void cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus(void* apObject);

void init_hknpVehicleDriverInputAnalogStatusTypeInfo()
{
	void* pType = getVtablehknpVehicleDriverInputAnalogStatus();
	hknpVehicleDriverInputAnalogStatusTypeInfo = "hknpVehicleDriverInputAnalogStatus";
	hknpVehicleDriverInputAnalogStatusTypeInfo_m_scopedName = "!hknpVehicleDriverInputAnalogStatus";
	hknpVehicleDriverInputAnalogStatusTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpVehicleDriverInputAnalogStatus;
	hknpVehicleDriverInputAnalogStatusTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpVehicleDriverInputAnalogStatus;
	hknpVehicleDriverInputAnalogStatusTypeInfo_m_vtable = pType;
	hknpVehicleDriverInputAnalogStatusTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hknpVehicleDriverInputAnalogStatusTypeInfo
