// Functions of Havok/behavior/behavior/classes/reflections/hkbGetUpModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de4290  Havok/behavior/behavior/classes/reflections/hkbGetUpModifierInternalStateReflection.cpp:68
namespace ns_finishLoadedObjecthkbGetUpModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbGetUpModifierInternalState_vftable;

void finishLoadedObjecthkbGetUpModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbGetUpModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbGetUpModifierInternalState

// @f4 0x141de42b0  Havok/behavior/behavior/classes/reflections/hkbGetUpModifierInternalStateReflection.cpp:74
namespace ns_cleanupLoadedObjecthkbGetUpModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbGetUpModifierInternalState;

struct hkbGetUpModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetUpModifierInternalState(hkbGetUpModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGetUpModifierInternalState

// @f4 0x141de42c0  Havok/behavior/behavior/classes/reflections/hkbGetUpModifierInternalStateReflection.cpp:78
extern unsigned char hkbGetUpModifierInternalState_vftable[];

void* getVtablehkbGetUpModifierInternalState()
{
    return hkbGetUpModifierInternalState_vftable;
}

// @f4 0x141de42d0  Havok/behavior/behavior/modifier/getup/hkbGetUpModifierInternalState.h:29
namespace ns_hkbGetUpModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbGetUpModifierInternalState;

struct hkbGetUpModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbGetUpModifierInternalState_vftable[];

hkbGetUpModifierInternalState* hkbGetUpModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbGetUpModifierInternalState* apArg1)
{
    apArg1->m0 = hkbGetUpModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbGetUpModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de42e0
namespace ns_hkbGetUpModifierInternalState_dtor {
struct hkbGetUpModifierInternalState;

struct hkbGetUpModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbGetUpModifierInternalState_dtor(hkbGetUpModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbGetUpModifierInternalState_dtor

// @f4 0x141de42f0  Havok/behavior/behavior/modifier/getup/hkbGetUpModifierInternalState.h:24
class hkbGetUpModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGetUpModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de4300  Havok/behavior/behavior/modifier/getup/hkbGetUpModifierInternalState.h:24
namespace ns_hkbGetUpModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbGetUpModifierInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbGetUpModifierInternalState_operator_delete

// @f4 0x141de4350
namespace ns_hkbGetUpModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbGetUpModifierInternalState_scalar_deleting_dtor

// @f4 0x142afcba0  Havok/behavior/behavior/classes/reflections/hkbGetUpModifierInternalStateReflection.cpp:58
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbGetUpModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbGetUpModifierInternalStateClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbGetUpModifierInternalStateClass()
{
    hkClass_ctor(hkbGetUpModifierInternalStateClass, "hkbGetUpModifierInternalState", hkReferencedObjectClass_2, 32,
                  0, 0, 0, 0, hkbGetUpModifierInternalStateClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142afcc10  Havok/behavior/behavior/classes/reflections/hkbGetUpModifierInternalStateReflection.cpp:100
namespace ns_init_hkbGetUpModifierInternalStateTypeInfo {
extern const char* hkbGetUpModifierInternalStateTypeInfo;
extern const char* hkbGetUpModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbGetUpModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbGetUpModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbGetUpModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbGetUpModifierInternalStateTypeInfo_m_size;
void* getVtablehkbGetUpModifierInternalState();
void finishLoadedObjecthkbGetUpModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbGetUpModifierInternalState(void* apObject);

void init_hkbGetUpModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbGetUpModifierInternalState();
	hkbGetUpModifierInternalStateTypeInfo = "hkbGetUpModifierInternalState";
	hkbGetUpModifierInternalStateTypeInfo_m_scopedName = "!hkbGetUpModifierInternalState";
	hkbGetUpModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGetUpModifierInternalState;
	hkbGetUpModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGetUpModifierInternalState;
	hkbGetUpModifierInternalStateTypeInfo_m_vtable = pType;
	hkbGetUpModifierInternalStateTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbGetUpModifierInternalStateTypeInfo
