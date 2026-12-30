// Functions of Havok/behavior/behavior/classes/reflections/hkbTimerModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de7920  Havok/behavior/behavior/classes/reflections/hkbTimerModifierInternalStateReflection.cpp:66
namespace ns_finishLoadedObjecthkbTimerModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbTimerModifierInternalState_vftable;

void finishLoadedObjecthkbTimerModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbTimerModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbTimerModifierInternalState

// @f4 0x141de7940  Havok/behavior/behavior/classes/reflections/hkbTimerModifierInternalStateReflection.cpp:72
namespace ns_cleanupLoadedObjecthkbTimerModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbTimerModifierInternalState;

struct hkbTimerModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbTimerModifierInternalState(hkbTimerModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbTimerModifierInternalState

// @f4 0x141de7950  Havok/behavior/behavior/classes/reflections/hkbTimerModifierInternalStateReflection.cpp:76
extern unsigned char hkbTimerModifierInternalState_vftable[];

void* getVtablehkbTimerModifierInternalState()
{
    return hkbTimerModifierInternalState_vftable;
}

// @f4 0x141de7960  Havok/behavior/behavior/modifier/timer/hkbTimerModifierInternalState.h:29
namespace ns_hkbTimerModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbTimerModifierInternalState;

struct hkbTimerModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbTimerModifierInternalState_vftable[];

hkbTimerModifierInternalState* hkbTimerModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbTimerModifierInternalState* apArg1)
{
    apArg1->m0 = hkbTimerModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbTimerModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de7970
namespace ns_hkbTimerModifierInternalState_dtor {
struct hkbTimerModifierInternalState;

struct hkbTimerModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbTimerModifierInternalState_dtor(hkbTimerModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbTimerModifierInternalState_dtor

// @f4 0x141de7980  Havok/behavior/behavior/modifier/timer/hkbTimerModifierInternalState.h:24
class hkbTimerModifierInternalState {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hkbTimerModifierInternalState::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}

// @f4 0x141de7990  Havok/behavior/behavior/modifier/timer/hkbTimerModifierInternalState.h:24
namespace ns_hkbTimerModifierInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbTimerModifierInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbTimerModifierInternalState_operator_delete

// @f4 0x141de79e0
namespace ns_hkbTimerModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbTimerModifierInternalState_scalar_deleting_dtor

// @f4 0x142afff40  Havok/behavior/behavior/classes/reflections/hkbTimerModifierInternalStateReflection.cpp:56
extern unsigned char hkbTimerModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbTimerModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbTimerModifierInternalStateClass()
{
    hkClass_ctor(hkbTimerModifierInternalStateClass, "hkbTimerModifierInternalState", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbTimerModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afffb0  Havok/behavior/behavior/classes/reflections/hkbTimerModifierInternalStateReflection.cpp:98
namespace ns_init_hkbTimerModifierInternalStateTypeInfo {
void finishLoadedObjecthkbTimerModifierInternalState(void* object);
void cleanupLoadedObjecthkbTimerModifierInternalState(void* object);
void* getVtablehkbTimerModifierInternalState();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbTimerModifierInternalStateTypeInfo;

// Registers the Havok type info for hkbTimerModifierInternalState (src: STRING "hkbTimerModifierInternalState").
void init_hkbTimerModifierInternalStateTypeInfo()
{
    void* classInfo = getVtablehkbTimerModifierInternalState();
    hkbTimerModifierInternalStateTypeInfo.name = "hkbTimerModifierInternalState";
    hkbTimerModifierInternalStateTypeInfo.scopedName = "!hkbTimerModifierInternalState";
    hkbTimerModifierInternalStateTypeInfo.finishLoaded = finishLoadedObjecthkbTimerModifierInternalState;
    hkbTimerModifierInternalStateTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbTimerModifierInternalState;
    hkbTimerModifierInternalStateTypeInfo.classInfo = classInfo;
    hkbTimerModifierInternalStateTypeInfo.size = 0x18;
}
}   // namespace ns_init_hkbTimerModifierInternalStateTypeInfo
