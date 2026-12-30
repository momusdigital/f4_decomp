// Functions of Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de38e0  Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectInternalStateReflection.cpp:81
namespace ns_finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState {
// Same code as 0x141df8ec0 (matched). Original name unknown.

uint64_t hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(uint64_t);

extern unsigned char hkbExtrapolatingTransitionEffectInternalState_vftable[];

void finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState(uint64_t p)
{
    if (!(p == 0)) {
        *reinterpret_cast<uint64_t*>((p + 16) - 0x10) = reinterpret_cast<uintptr_t>(hkbExtrapolatingTransitionEffectInternalState_vftable);
        hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag((p + 16));
    }
}
}   // namespace ns_finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState

// @f4 0x141de3910  Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectInternalStateReflection.cpp:87
namespace ns_cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbExtrapolatingTransitionEffectInternalState;

struct hkbExtrapolatingTransitionEffectInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState(hkbExtrapolatingTransitionEffectInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState

// @f4 0x141de3920  Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectInternalStateReflection.cpp:91
namespace ns_getVtablehkbExtrapolatingTransitionEffectInternalState {
extern "C" void hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag(void* self, int flag);
extern "C" char hkbExtrapolatingTransitionEffectInternalState_vftable;

struct hkObj
{
    void* m_vtable;
    char m_pad[0x10];
    char m_rest[0x160];
};

// src: PC_PDB_2019 0x141de3920
void* getVtablehkbExtrapolatingTransitionEffectInternalState()
{
    hkObj u;
    u.m_vtable = &hkbExtrapolatingTransitionEffectInternalState_vftable;
    hkbGeneratorSyncInfo_ctor_hkFinishLoadedObjectFlag((char*)&u + 0x10, 0);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbExtrapolatingTransitionEffectInternalState

// @f4 0x141de3980
namespace ns_hkbExtrapolatingTransitionEffectInternalState_dtor {
struct hkbExtrapolatingTransitionEffectInternalState;
struct hkMemoryAllocator;

class hkQsTransformf;
struct hkbExtrapolatingTransitionEffectInternalState
{
    void* m0; // +0x0
    uint8_t pad8[0x138];
    hkQsTransformf* m_pose_m_data; // +0x140
    int m_pose_m_size; // +0x148
    int m_pose_m_capacityAndFlags; // +0x14c
    hkQsTransformf* m_additivePose_m_data; // +0x150
    int m_additivePose_m_size; // +0x158
    int m_additivePose_m_capacityAndFlags; // +0x15c
    void* m_boneWeights_m_data; // +0x160
    int m_boneWeights_m_size; // +0x168
    int m_boneWeights_m_capacityAndFlags; // +0x16c
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];

void* hkbExtrapolatingTransitionEffectInternalState_dtor(hkbExtrapolatingTransitionEffectInternalState* apArg1)
{
    int value = apArg1->m_boneWeights_m_capacityAndFlags;
    apArg1->m_boneWeights_m_size = 0;
    if (value >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_boneWeights_m_data, (value & 0x3fffffff) * 4);
    }
    apArg1->m_boneWeights_m_data = 0;
    apArg1->m_boneWeights_m_capacityAndFlags = 0x80000000;
    int value3 = (&apArg1->m_additivePose_m_capacityAndFlags)[0];
    apArg1->m_additivePose_m_size = 0;
    if (value3 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_additivePose_m_data, ((value3 & 0x3fffffff) + (value3 & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m_additivePose_m_data = 0;
    (&apArg1->m_additivePose_m_capacityAndFlags)[0] = 0x80000000;
    int value5 = apArg1->m_pose_m_capacityAndFlags;
    apArg1->m_pose_m_size = 0;
    if (value5 >= 0)
    {
        ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(apArg1->m_pose_m_data, ((value5 & 0x3fffffff) + (value5 & 0x3fffffff) * 2) * 0x10);
    }
    apArg1->m_pose_m_data = 0;
    (&apArg1->m_pose_m_capacityAndFlags)[0] = 0x80000000;
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkbExtrapolatingTransitionEffectInternalState_dtor

// @f4 0x141de3a90  Havok/behavior/behavior/transitioneffect/blending/extrapolating/hkbExtrapolatingTransitionEffectInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbExtrapolatingTransitionEffectInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x141de3ae0
namespace ns_hkbExtrapolatingTransitionEffectInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbExtrapolatingTransitionEffectInternalState_dtor(void* self);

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
    hkbExtrapolatingTransitionEffectInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x180 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbExtrapolatingTransitionEffectInternalState_scalar_deleting_dtor

// @f4 0x142afc310  Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectInternalStateReflection.cpp:71
extern unsigned char hkbExtrapolatingTransitionEffectInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbExtrapolatingTransitionEffectInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbExtrapolatingTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbExtrapolatingTransitionEffectInternalStateClass, "hkbExtrapolatingTransitionEffectInternalState", hkReferencedObjectClass_2, 384, 0, 0, 0, 0, hkbExtrapolatingTransitionEffectInternalStateClass_Members, 11, 0, 0, 0, 1);
}

// @f4 0x142afc380  Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectInternalStateReflection.cpp:113
extern const char* hkbExtrapolatingTransitionEffectInternalStateTypeInfo;
extern const char* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_scopedName;
extern void* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_size;
void* getVtablehkbExtrapolatingTransitionEffectInternalState();
void finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState(void* apObject);
void cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState(void* apObject);

void init_hkbExtrapolatingTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbExtrapolatingTransitionEffectInternalState();
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo = "hkbExtrapolatingTransitionEffectInternalState";
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_scopedName = "!hkbExtrapolatingTransitionEffectInternalState";
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState;
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState;
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_vtable = pType;
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_size = 0x180;
}
