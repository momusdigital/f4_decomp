// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de1580  Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierInternalStateReflection.cpp:66
namespace ns_finishLoadedObjecthkbComputeRotationToTargetModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbComputeRotationToTargetModifierInternalState_vftable;

void finishLoadedObjecthkbComputeRotationToTargetModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbComputeRotationToTargetModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbComputeRotationToTargetModifierInternalState

// @f4 0x141de15a0  Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierInternalStateReflection.cpp:72
namespace ns_cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbComputeRotationToTargetModifierInternalState;

struct hkbComputeRotationToTargetModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState(hkbComputeRotationToTargetModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState

// @f4 0x141de15b0  Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierInternalStateReflection.cpp:76
extern unsigned char hkbComputeRotationToTargetModifierInternalState_vftable[];

void* getVtablehkbComputeRotationToTargetModifierInternalState()
{
    return hkbComputeRotationToTargetModifierInternalState_vftable;
}

// @f4 0x141de15c0  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierInternalState.h:29
namespace ns_hkbComputeRotationToTargetModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbComputeRotationToTargetModifierInternalState;

struct hkbComputeRotationToTargetModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbComputeRotationToTargetModifierInternalState_vftable[];

hkbComputeRotationToTargetModifierInternalState* hkbComputeRotationToTargetModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbComputeRotationToTargetModifierInternalState* apArg1)
{
    apArg1->m0 = hkbComputeRotationToTargetModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbComputeRotationToTargetModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de15d0
namespace ns_hkbComputeRotationToTargetModifierInternalState_dtor {
struct hkbComputeRotationToTargetModifierInternalState;

struct hkbComputeRotationToTargetModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbComputeRotationToTargetModifierInternalState_dtor(hkbComputeRotationToTargetModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbComputeRotationToTargetModifierInternalState_dtor

// @f4 0x141de15e0  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierInternalState.h:24
// src: PC_PDB_2019 0x141de15e0  static void* hkbComputeRotationToTargetModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbComputeRotationToTargetModifierInternalState_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141de15f0  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbComputeRotationToTargetModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141de1640
namespace ns_hkbComputeRotationToTargetModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbComputeRotationToTargetModifierInternalState_scalar_deleting_dtor

// @f4 0x142afaf10  Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierInternalStateReflection.cpp:56
extern unsigned char hkbComputeRotationToTargetModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbComputeRotationToTargetModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeRotationToTargetModifierInternalStateClass()
{
    hkClass_ctor(hkbComputeRotationToTargetModifierInternalStateClass, "hkbComputeRotationToTargetModifierInternalState", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbComputeRotationToTargetModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afaf80  Havok/behavior/behavior/classes/reflections/hkbComputeRotationToTargetModifierInternalStateReflection.cpp:98
namespace ns_init_hkbComputeRotationToTargetModifierInternalStateTypeInfo {
struct ReflectionType
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int32_t finishing);
    void (*cleanupObject)(void* object);
    const void* vtable;
    size_t size;
};

extern ReflectionType hkbComputeRotationToTargetModifierInternalStateTypeInfo;

void finishLoadedObjecthkbComputeRotationToTargetModifierInternalState(void* object, int32_t finishing);
void cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState(void* object);
const void* getVtablehkbComputeRotationToTargetModifierInternalState();

void init_hkbComputeRotationToTargetModifierInternalStateTypeInfo()
{
    const void* vtable = getVtablehkbComputeRotationToTargetModifierInternalState();
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.name = "hkbComputeRotationToTargetModifierInternalState";
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.scopedName = "!hkbComputeRotationToTargetModifierInternalState";
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.finishLoadedObject = finishLoadedObjecthkbComputeRotationToTargetModifierInternalState;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.cleanupObject = cleanupLoadedObjecthkbComputeRotationToTargetModifierInternalState;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.vtable = vtable;
    hkbComputeRotationToTargetModifierInternalStateTypeInfo.size = 32;
}
}   // namespace ns_init_hkbComputeRotationToTargetModifierInternalStateTypeInfo
