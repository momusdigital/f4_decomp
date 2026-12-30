// Functions of Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de1240  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierInternalStateReflection.cpp:69
namespace ns_finishLoadedObjecthkbComputeDirectionModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbComputeDirectionModifierInternalState_vftable;

void finishLoadedObjecthkbComputeDirectionModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbComputeDirectionModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbComputeDirectionModifierInternalState

// @f4 0x141de1260  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierInternalStateReflection.cpp:75
namespace ns_cleanupLoadedObjecthkbComputeDirectionModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbComputeDirectionModifierInternalState;

struct hkbComputeDirectionModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbComputeDirectionModifierInternalState(hkbComputeDirectionModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbComputeDirectionModifierInternalState

// @f4 0x141de1270  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierInternalStateReflection.cpp:79
namespace ns_getVtablehkbComputeDirectionModifierInternalState {
extern unsigned char hkbComputeDirectionModifierInternalState_vftable[];

void* getVtablehkbComputeDirectionModifierInternalState()
{
    return hkbComputeDirectionModifierInternalState_vftable;
}
}   // namespace ns_getVtablehkbComputeDirectionModifierInternalState

// @f4 0x141de1280  Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierInternalState.h:29
namespace ns_hkbComputeDirectionModifierInternalState_ctor_hkFinishLoadedObjectFlag {
struct hkbComputeDirectionModifierInternalState;

struct hkbComputeDirectionModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbComputeDirectionModifierInternalState_vftable[];

hkbComputeDirectionModifierInternalState* hkbComputeDirectionModifierInternalState_ctor_hkFinishLoadedObjectFlag(hkbComputeDirectionModifierInternalState* apArg1)
{
    apArg1->m0 = hkbComputeDirectionModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbComputeDirectionModifierInternalState_ctor_hkFinishLoadedObjectFlag

// @f4 0x141de1290
namespace ns_hkbComputeDirectionModifierInternalState_dtor {
struct hkbComputeDirectionModifierInternalState;

struct hkbComputeDirectionModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hkbComputeDirectionModifierInternalState_dtor(hkbComputeDirectionModifierInternalState* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbComputeDirectionModifierInternalState_dtor

// @f4 0x141de12a0  Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierInternalState.h:24
// src: PC_PDB_2019 0x141de12a0  static void* hkbComputeDirectionModifierInternalState::operator new(unsigned __int64, void* p)
void* hkbComputeDirectionModifierInternalState_operator_new(unsigned __int64 size, void* p)
{
    return p;
}

// @f4 0x141de12b0  Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbComputeDirectionModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141de1300
namespace ns_hkbComputeDirectionModifierInternalState_scalar_deleting_dtor {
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
}   // namespace ns_hkbComputeDirectionModifierInternalState_scalar_deleting_dtor

// @f4 0x142afabd0  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierInternalStateReflection.cpp:59
extern unsigned char hkbComputeDirectionModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbComputeDirectionModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeDirectionModifierInternalStateClass()
{
    hkClass_ctor(hkbComputeDirectionModifierInternalStateClass, "hkbComputeDirectionModifierInternalState", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbComputeDirectionModifierInternalStateClass_Members, 4, 0, 0, 0, 0);
}

// @f4 0x142afac40  Havok/behavior/behavior/classes/reflections/hkbComputeDirectionModifierInternalStateReflection.cpp:101
namespace ns_init_hkbComputeDirectionModifierInternalStateTypeInfo {
extern const char* hkbComputeDirectionModifierInternalStateTypeInfo;
extern const char* hkbComputeDirectionModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbComputeDirectionModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbComputeDirectionModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbComputeDirectionModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbComputeDirectionModifierInternalStateTypeInfo_m_size;
void* getVtablehkbComputeDirectionModifierInternalState();
void finishLoadedObjecthkbComputeDirectionModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbComputeDirectionModifierInternalState(void* apObject);

void init_hkbComputeDirectionModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbComputeDirectionModifierInternalState();
	hkbComputeDirectionModifierInternalStateTypeInfo = "hkbComputeDirectionModifierInternalState";
	hkbComputeDirectionModifierInternalStateTypeInfo_m_scopedName = "!hkbComputeDirectionModifierInternalState";
	hkbComputeDirectionModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbComputeDirectionModifierInternalState;
	hkbComputeDirectionModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbComputeDirectionModifierInternalState;
	hkbComputeDirectionModifierInternalStateTypeInfo_m_vtable = pType;
	hkbComputeDirectionModifierInternalStateTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbComputeDirectionModifierInternalStateTypeInfo
