// Functions of Havok/behavior/behavior/classes/reflections/hkbLookAtModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de51c0  Havok/behavior/behavior/classes/reflections/hkbLookAtModifierInternalStateReflection.cpp:68
namespace ns_finishLoadedObjecthkbLookAtModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbLookAtModifierInternalState_vftable;

void finishLoadedObjecthkbLookAtModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbLookAtModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbLookAtModifierInternalState

// @f4 0x141de51e0  Havok/behavior/behavior/classes/reflections/hkbLookAtModifierInternalStateReflection.cpp:74
namespace ns_cleanupLoadedObjecthkbLookAtModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbLookAtModifierInternalState;

struct hkbLookAtModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLookAtModifierInternalState(hkbLookAtModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbLookAtModifierInternalState

// @f4 0x141de51f0  Havok/behavior/behavior/classes/reflections/hkbLookAtModifierInternalStateReflection.cpp:78
extern unsigned char hkbLookAtModifierInternalState_vftable[];

void* getVtablehkbLookAtModifierInternalState()
{
    return hkbLookAtModifierInternalState_vftable;
}

// @f4 0x141de5200  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierInternalState.h:29
namespace ns_hkbLookAtModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbLookAtModifierInternalState;

struct hkbLookAtModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbLookAtModifierInternalState_vftable[];

hkbLookAtModifierInternalState* hkbLookAtModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbLookAtModifierInternalState* apArg1)
{
    apArg1->m0 = hkbLookAtModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbLookAtModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de5210
namespace ns_hkbLookAtModifierInternalState_dtor {
struct hkbLookAtModifierInternalState;

struct hkbLookAtModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbLookAtModifierInternalState_dtor(hkbLookAtModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbLookAtModifierInternalState_dtor

// @f4 0x141de5220  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierInternalState.h:24
class hkbLookAtModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbLookAtModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de5230  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierInternalState.h:24
namespace ns_hkbLookAtModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbLookAtModifierInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbLookAtModifierInternalState_operator_delete

// @f4 0x141de5280
namespace ns_hkbLookAtModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbLookAtModifierInternalState_scalar_deleting_dtor

// @f4 0x142afd920  Havok/behavior/behavior/classes/reflections/hkbLookAtModifierInternalStateReflection.cpp:58
extern unsigned char hkbLookAtModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbLookAtModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbLookAtModifierInternalStateClass()
{
    hkClass_ctor(hkbLookAtModifierInternalStateClass, "hkbLookAtModifierInternalState", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbLookAtModifierInternalStateClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142afd990  Havok/behavior/behavior/classes/reflections/hkbLookAtModifierInternalStateReflection.cpp:100
namespace ns_init_hkbLookAtModifierInternalStateTypeInfo {
// src: modding community (Havok hkTypeInfo)
struct LocalHkTypeInfo
{
    const char* typeName;       // 0x00
    const char* scopedName;     // 0x08
    void (*finishLoaded)();     // 0x10
    void (*cleanupLoaded)();    // 0x18
    const void* vtable;         // 0x20
    uint64_t    size;           // 0x28
};

extern LocalHkTypeInfo hkbLookAtModifierInternalStateTypeInfo;

const void* getVtablehkbLookAtModifierInternalState(); // the class's vtable
void        finishLoadedObjecthkbLookAtModifierInternalState(); // finishes a loaded object
void        cleanupLoadedObjecthkbLookAtModifierInternalState(); // cleans up a loaded object

// Static initialiser: the type info of hkbLookAtModifierInternalState.
void init_hkbLookAtModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbLookAtModifierInternalState();
    hkbLookAtModifierInternalStateTypeInfo.typeName = "hkbLookAtModifierInternalState";
    hkbLookAtModifierInternalStateTypeInfo.scopedName = "!hkbLookAtModifierInternalState";
    hkbLookAtModifierInternalStateTypeInfo.finishLoaded = finishLoadedObjecthkbLookAtModifierInternalState;
    hkbLookAtModifierInternalStateTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbLookAtModifierInternalState;
    hkbLookAtModifierInternalStateTypeInfo.vtable = vtable;
    hkbLookAtModifierInternalStateTypeInfo.size = 0x30;
}
}   // namespace ns_init_hkbLookAtModifierInternalStateTypeInfo
