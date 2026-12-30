// Functions of Havok/behavior/behavior/classes/reflections/hkbEventDrivenModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de2750  Havok/behavior/behavior/classes/reflections/hkbEventDrivenModifierInternalStateReflection.cpp:66
namespace ns_finishLoadedObjecthkbEventDrivenModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbEventDrivenModifierInternalState_vftable;

void finishLoadedObjecthkbEventDrivenModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbEventDrivenModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbEventDrivenModifierInternalState

// @f4 0x141de2770  Havok/behavior/behavior/classes/reflections/hkbEventDrivenModifierInternalStateReflection.cpp:72
namespace ns_cleanupLoadedObjecthkbEventDrivenModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbEventDrivenModifierInternalState;

struct hkbEventDrivenModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventDrivenModifierInternalState(hkbEventDrivenModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventDrivenModifierInternalState

// @f4 0x141de2780  Havok/behavior/behavior/classes/reflections/hkbEventDrivenModifierInternalStateReflection.cpp:76
extern unsigned char hkbEventDrivenModifierInternalState_vftable[];

void* getVtablehkbEventDrivenModifierInternalState()
{
    return hkbEventDrivenModifierInternalState_vftable;
}

// @f4 0x141de2790  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifierInternalState.h:29
namespace ns_hkbEventDrivenModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbEventDrivenModifierInternalState;

struct hkbEventDrivenModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbEventDrivenModifierInternalState_vftable[];

hkbEventDrivenModifierInternalState* hkbEventDrivenModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbEventDrivenModifierInternalState* apArg1)
{
    apArg1->m0 = hkbEventDrivenModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbEventDrivenModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de27a0
namespace ns_hkbEventDrivenModifierInternalState_dtor {
struct hkbEventDrivenModifierInternalState;

struct hkbEventDrivenModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbEventDrivenModifierInternalState_dtor(hkbEventDrivenModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbEventDrivenModifierInternalState_dtor

// @f4 0x141de27b0  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifierInternalState.h:24
class hkbEventDrivenModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbEventDrivenModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de27c0  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifierInternalState.h:24
namespace ns_hkbEventDrivenModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbEventDrivenModifierInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbEventDrivenModifierInternalState_operator_delete

// @f4 0x141de2810
namespace ns_hkbEventDrivenModifierInternalState_scalar_deleting_dtor {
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
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbEventDrivenModifierInternalState_scalar_deleting_dtor

// @f4 0x142afbba0  Havok/behavior/behavior/classes/reflections/hkbEventDrivenModifierInternalStateReflection.cpp:56
extern unsigned char hkbEventDrivenModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventDrivenModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventDrivenModifierInternalStateClass()
{
    hkClass_ctor(hkbEventDrivenModifierInternalStateClass, "hkbEventDrivenModifierInternalState", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbEventDrivenModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afbc10  Havok/behavior/behavior/classes/reflections/hkbEventDrivenModifierInternalStateReflection.cpp:98
namespace ns_init_hkbEventDrivenModifierInternalStateTypeInfo {
extern const char* hkbEventDrivenModifierInternalStateTypeInfo;
extern const char* hkbEventDrivenModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbEventDrivenModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventDrivenModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventDrivenModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbEventDrivenModifierInternalStateTypeInfo_m_size;
void* getVtablehkbEventDrivenModifierInternalState();
void finishLoadedObjecthkbEventDrivenModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbEventDrivenModifierInternalState(void* apObject);

void init_hkbEventDrivenModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEventDrivenModifierInternalState();
	hkbEventDrivenModifierInternalStateTypeInfo = "hkbEventDrivenModifierInternalState";
	hkbEventDrivenModifierInternalStateTypeInfo_m_scopedName = "!hkbEventDrivenModifierInternalState";
	hkbEventDrivenModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventDrivenModifierInternalState;
	hkbEventDrivenModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventDrivenModifierInternalState;
	hkbEventDrivenModifierInternalStateTypeInfo_m_vtable = pType;
	hkbEventDrivenModifierInternalStateTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbEventDrivenModifierInternalStateTypeInfo
