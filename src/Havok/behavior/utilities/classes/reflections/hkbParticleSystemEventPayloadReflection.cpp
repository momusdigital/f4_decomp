// Functions of Havok/behavior/utilities/classes/reflections/hkbParticleSystemEventPayloadReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141dee900  Havok/behavior/utilities/classes/reflections/hkbParticleSystemEventPayloadReflection.cpp:188
namespace ns_finishLoadedObjecthkbParticleSystemEventPayload {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbParticleSystemEventPayload_vftable;

void finishLoadedObjecthkbParticleSystemEventPayload(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbParticleSystemEventPayload_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbParticleSystemEventPayload

// @f4 0x141dee920  Havok/behavior/utilities/classes/reflections/hkbParticleSystemEventPayloadReflection.cpp:194
namespace ns_cleanupLoadedObjecthkbParticleSystemEventPayload {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbParticleSystemEventPayload;

struct hkbParticleSystemEventPayload
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbParticleSystemEventPayload(hkbParticleSystemEventPayload* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbParticleSystemEventPayload

// @f4 0x141dee930  Havok/behavior/utilities/classes/reflections/hkbParticleSystemEventPayloadReflection.cpp:198
namespace ns_getVtablehkbParticleSystemEventPayload {
extern unsigned char hkbParticleSystemEventPayload_vftable[];

void* getVtablehkbParticleSystemEventPayload()
{
    return hkbParticleSystemEventPayload_vftable;
}
}   // namespace ns_getVtablehkbParticleSystemEventPayload

// @f4 0x141dee940  Havok/common/base/types/hkBaseTypes.h:749
struct Obj
{
    void* hkEnum_hkbParticleSystemEventPayload_SystemType_unsigned_char_ctor();
};

void* Obj::hkEnum_hkbParticleSystemEventPayload_SystemType_unsigned_char_ctor()
{
    return this;
}

// @f4 0x141dee950  Havok/behavior/utilities/payload/particlesystem/hkbParticleSystemEventPayload.h:53
namespace ns_hkbParticleSystemEventPayload_ctor {
struct hkbParticleSystemEventPayload;

struct hkbParticleSystemEventPayload
{
    void* m0; // +0x0
};

extern unsigned char hkbParticleSystemEventPayload_vftable[];

hkbParticleSystemEventPayload* hkbParticleSystemEventPayload_ctor(hkbParticleSystemEventPayload* apArg1)
{
    apArg1->m0 = hkbParticleSystemEventPayload_vftable;
    return apArg1;
}
}   // namespace ns_hkbParticleSystemEventPayload_ctor

// @f4 0x141dee960
namespace ns_hkbParticleSystemEventPayload_dtor {
struct hkbParticleSystemEventPayload;

struct hkbParticleSystemEventPayload
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbParticleSystemEventPayload_dtor(hkbParticleSystemEventPayload* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbParticleSystemEventPayload_dtor

// @f4 0x141dee970  Havok/behavior/utilities/payload/particlesystem/hkbParticleSystemEventPayload.h:23
// src: PC_PDB_2019 0x141dee970
class hkbParticleSystemEventPayload {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbParticleSystemEventPayload::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141dee980  Havok/behavior/utilities/payload/particlesystem/hkbParticleSystemEventPayload.h:23
namespace ns_hkbParticleSystemEventPayload_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbParticleSystemEventPayload_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbParticleSystemEventPayload_operator_delete

// @f4 0x141dee9d0
namespace ns_hkbParticleSystemEventPayload_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x50 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbParticleSystemEventPayload_scalar_deleting_dtor

// @f4 0x142b04ce0  Havok/behavior/utilities/classes/reflections/hkbParticleSystemEventPayloadReflection.cpp:178
extern unsigned char hkbParticleSystemEventPayloadEnums[];
extern unsigned char hkbParticleSystemEventPayload_Default[];
extern unsigned char hkbParticleSystemEventPayloadClass_Members[];
extern unsigned char hkbEventPayloadClass[];
extern unsigned char hkbParticleSystemEventPayloadClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbParticleSystemEventPayloadClass()
{
    hkClass_ctor(hkbParticleSystemEventPayloadClass, "hkbParticleSystemEventPayload", hkbEventPayloadClass, 80, 0, 0, hkbParticleSystemEventPayloadEnums, 1, hkbParticleSystemEventPayloadClass_Members, 6, hkbParticleSystemEventPayload_Default, 0, 0, 0);
}

// @f4 0x142b04d60  Havok/behavior/utilities/classes/reflections/hkbParticleSystemEventPayloadReflection.cpp:130
extern void* hkbParticleSystemEventPayloadSystemTypeEnum;
extern void* hkbParticleSystemEventPayloadClass_Members_0_m_enum;

void* init_hkbParticleSystemEventPayloadClass_Members()
{
    hkbParticleSystemEventPayloadClass_Members_0_m_enum = hkbParticleSystemEventPayloadSystemTypeEnum;
    return hkbParticleSystemEventPayloadSystemTypeEnum;
}

// @f4 0x142b04d70  Havok/behavior/utilities/classes/reflections/hkbParticleSystemEventPayloadReflection.cpp:220
namespace ns_init_hkbParticleSystemEventPayloadTypeInfo {
extern const void* hkbParticleSystemEventPayloadTypeInfo;
extern const void* hkbParticleSystemEventPayloadTypeInfo_m_scopedName;
extern void (*hkbParticleSystemEventPayloadTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbParticleSystemEventPayloadTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbParticleSystemEventPayloadTypeInfo_m_vtable;
extern unsigned __int64 hkbParticleSystemEventPayloadTypeInfo_m_size;
extern char str_hkbParticleSystemEventPayload[];
extern char str_hkbParticleSystemEventPayload_2[];
void* getVtablehkbParticleSystemEventPayload();
void finishLoadedObjecthkbParticleSystemEventPayload();
void cleanupLoadedObjecthkbParticleSystemEventPayload();

void init_hkbParticleSystemEventPayloadTypeInfo()
{
	void* pResult = getVtablehkbParticleSystemEventPayload();
	hkbParticleSystemEventPayloadTypeInfo = str_hkbParticleSystemEventPayload;
	hkbParticleSystemEventPayloadTypeInfo_m_scopedName = str_hkbParticleSystemEventPayload_2;
	hkbParticleSystemEventPayloadTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbParticleSystemEventPayload;
	hkbParticleSystemEventPayloadTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbParticleSystemEventPayload;
	hkbParticleSystemEventPayloadTypeInfo_m_vtable = pResult;
	hkbParticleSystemEventPayloadTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbParticleSystemEventPayloadTypeInfo
