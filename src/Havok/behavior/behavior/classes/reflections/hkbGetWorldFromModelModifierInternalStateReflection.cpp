// Functions of Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierInternalStateReflection in the original source (src: PDB 1.10.155).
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

// @f4 0x141de4430  Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierInternalStateReflection.cpp:67
namespace ns_finishLoadedObjecthkbGetWorldFromModelModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbGetWorldFromModelModifierInternalState_vftable;

void finishLoadedObjecthkbGetWorldFromModelModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbGetWorldFromModelModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbGetWorldFromModelModifierInternalState

// @f4 0x141de4450  Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierInternalStateReflection.cpp:73
namespace ns_cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbGetWorldFromModelModifierInternalState;

struct hkbGetWorldFromModelModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState(hkbGetWorldFromModelModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState

// @f4 0x141de4460  Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierInternalStateReflection.cpp:77
extern unsigned char hkbGetWorldFromModelModifierInternalState_vftable[];

void* getVtablehkbGetWorldFromModelModifierInternalState()
{
    return hkbGetWorldFromModelModifierInternalState_vftable;
}

// @f4 0x141de4470  Havok/behavior/behavior/modifier/getworldfrommodel/hkbGetWorldFromModelModifierInternalState.h:29
namespace ns_hkbGetWorldFromModelModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbGetWorldFromModelModifierInternalState;

struct hkbGetWorldFromModelModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbGetWorldFromModelModifierInternalState_vftable[];

hkbGetWorldFromModelModifierInternalState* hkbGetWorldFromModelModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbGetWorldFromModelModifierInternalState* apArg1)
{
    apArg1->m0 = hkbGetWorldFromModelModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbGetWorldFromModelModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de4480
namespace ns_hkbGetWorldFromModelModifierInternalState_dtor {
struct hkbGetWorldFromModelModifierInternalState;

struct hkbGetWorldFromModelModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbGetWorldFromModelModifierInternalState_dtor(hkbGetWorldFromModelModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbGetWorldFromModelModifierInternalState_dtor

// @f4 0x141de4490  Havok/behavior/behavior/modifier/getworldfrommodel/hkbGetWorldFromModelModifierInternalState.h:24
class hkbGetWorldFromModelModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbGetWorldFromModelModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de44a0  Havok/behavior/behavior/modifier/getworldfrommodel/hkbGetWorldFromModelModifierInternalState.h:24
namespace ns_hkbGetWorldFromModelModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbGetWorldFromModelModifierInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbGetWorldFromModelModifierInternalState_operator_delete

// @f4 0x141de44f0
namespace ns_hkbGetWorldFromModelModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbGetWorldFromModelModifierInternalState_scalar_deleting_dtor

// @f4 0x142afcd40  Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierInternalStateReflection.cpp:57
extern unsigned char hkbGetWorldFromModelModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbGetWorldFromModelModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbGetWorldFromModelModifierInternalStateClass()
{
    hkClass_ctor(hkbGetWorldFromModelModifierInternalStateClass, "hkbGetWorldFromModelModifierInternalState", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbGetWorldFromModelModifierInternalStateClass_Members, 2, 0, 0, 0, 0);
}

// @f4 0x142afcdb0  Havok/behavior/behavior/classes/reflections/hkbGetWorldFromModelModifierInternalStateReflection.cpp:99
namespace ns_init_hkbGetWorldFromModelModifierInternalStateTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* signature;
    void (*finishLoadedObject)(void*, int32_t);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t objectSize;
};

extern HavokTypeInfo hkbGetWorldFromModelModifierInternalStateTypeInfo;
void finishLoadedObjecthkbGetWorldFromModelModifierInternalState(void* object, int32_t finishing);
void cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState(void* object);
const void* getVtablehkbGetWorldFromModelModifierInternalState();

void init_hkbGetWorldFromModelModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbGetWorldFromModelModifierInternalState();
    hkbGetWorldFromModelModifierInternalStateTypeInfo.name = "hkbGetWorldFromModelModifierInternalState";
    hkbGetWorldFromModelModifierInternalStateTypeInfo.signature = "!hkbGetWorldFromModelModifierInternalState";
    hkbGetWorldFromModelModifierInternalStateTypeInfo.finishLoadedObject = finishLoadedObjecthkbGetWorldFromModelModifierInternalState;
    hkbGetWorldFromModelModifierInternalStateTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbGetWorldFromModelModifierInternalState;
    hkbGetWorldFromModelModifierInternalStateTypeInfo.vtable = vtable;
    hkbGetWorldFromModelModifierInternalStateTypeInfo.objectSize = 0x30;
}
}   // namespace ns_init_hkbGetWorldFromModelModifierInternalStateTypeInfo
