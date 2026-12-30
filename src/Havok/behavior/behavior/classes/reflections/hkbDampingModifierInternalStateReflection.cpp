// Functions of Havok/behavior/behavior/classes/reflections/hkbDampingModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de1720  Havok/behavior/behavior/classes/reflections/hkbDampingModifierInternalStateReflection.cpp:71
namespace ns_finishLoadedObjecthkbDampingModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbDampingModifierInternalState_vftable;

void finishLoadedObjecthkbDampingModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbDampingModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbDampingModifierInternalState

// @f4 0x141de1740  Havok/behavior/behavior/classes/reflections/hkbDampingModifierInternalStateReflection.cpp:77
namespace ns_cleanupLoadedObjecthkbDampingModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbDampingModifierInternalState;

struct hkbDampingModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDampingModifierInternalState(hkbDampingModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDampingModifierInternalState

// @f4 0x141de1750  Havok/behavior/behavior/classes/reflections/hkbDampingModifierInternalStateReflection.cpp:81
extern unsigned char hkbDampingModifierInternalState_vftable[];

void* getVtablehkbDampingModifierInternalState()
{
    return hkbDampingModifierInternalState_vftable;
}

// @f4 0x141de1760  Havok/behavior/behavior/modifier/damping/hkbDampingModifierInternalState.h:29
namespace ns_hkbDampingModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbDampingModifierInternalState;

struct hkbDampingModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbDampingModifierInternalState_vftable[];

hkbDampingModifierInternalState* hkbDampingModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbDampingModifierInternalState* apArg1)
{
    apArg1->m0 = hkbDampingModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbDampingModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de1770
namespace ns_hkbDampingModifierInternalState_dtor {
struct hkbDampingModifierInternalState;

struct hkbDampingModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbDampingModifierInternalState_dtor(hkbDampingModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbDampingModifierInternalState_dtor

// @f4 0x141de1780  Havok/behavior/behavior/modifier/damping/hkbDampingModifierInternalState.h:24
class hkbDampingModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbDampingModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de1790  Havok/behavior/behavior/modifier/damping/hkbDampingModifierInternalState.h:24
namespace ns_hkbDampingModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbDampingModifierInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbDampingModifierInternalState_operator_delete

// @f4 0x141de17e0
namespace ns_hkbDampingModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbDampingModifierInternalState_scalar_deleting_dtor

// @f4 0x142afb0b0  Havok/behavior/behavior/classes/reflections/hkbDampingModifierInternalStateReflection.cpp:61
extern unsigned char hkbDampingModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbDampingModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbDampingModifierInternalStateClass()
{
    hkClass_ctor(hkbDampingModifierInternalStateClass, "hkbDampingModifierInternalState", hkReferencedObjectClass_2, 80, 0, 0, 0, 0, hkbDampingModifierInternalStateClass_Members, 6, 0, 0, 0, 0);
}

// @f4 0x142afb120  Havok/behavior/behavior/classes/reflections/hkbDampingModifierInternalStateReflection.cpp:103
namespace ns_init_hkbDampingModifierInternalStateTypeInfo {
extern const void* hkbDampingModifierInternalStateTypeInfo;
extern const void* hkbDampingModifierInternalStateTypeInfo_m_scopedName;
extern void (*hkbDampingModifierInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbDampingModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbDampingModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbDampingModifierInternalStateTypeInfo_m_size;
extern char str_hkbDampingModifierInternalState[];
extern char str_hkbDampingModifierInternalState_2[];
void* getVtablehkbDampingModifierInternalState();
void finishLoadedObjecthkbDampingModifierInternalState();
void cleanupLoadedObjecthkbDampingModifierInternalState();

void init_hkbDampingModifierInternalStateTypeInfo()
{
	void* pResult = getVtablehkbDampingModifierInternalState();
	hkbDampingModifierInternalStateTypeInfo = str_hkbDampingModifierInternalState;
	hkbDampingModifierInternalStateTypeInfo_m_scopedName = str_hkbDampingModifierInternalState_2;
	hkbDampingModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbDampingModifierInternalState;
	hkbDampingModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbDampingModifierInternalState;
	hkbDampingModifierInternalStateTypeInfo_m_vtable = pResult;
	hkbDampingModifierInternalStateTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbDampingModifierInternalStateTypeInfo
