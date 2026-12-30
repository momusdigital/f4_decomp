// Functions of Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "types/hkQsTransformf.h"

// @f4 0x141de05d0  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectInternalStateReflection.cpp:82
namespace ns_finishLoadedObjecthkbBlendingTransitionEffectInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbBlendingTransitionEffectInternalState_vftable;

void finishLoadedObjecthkbBlendingTransitionEffectInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbBlendingTransitionEffectInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbBlendingTransitionEffectInternalState

// @f4 0x141de05f0  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectInternalStateReflection.cpp:88
namespace ns_cleanupLoadedObjecthkbBlendingTransitionEffectInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbBlendingTransitionEffectInternalState;

struct hkbBlendingTransitionEffectInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBlendingTransitionEffectInternalState(hkbBlendingTransitionEffectInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBlendingTransitionEffectInternalState

// @f4 0x141de0600  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectInternalStateReflection.cpp:92
namespace ns_getVtablehkbBlendingTransitionEffectInternalState {
extern unsigned char hkbBlendingTransitionEffectInternalState_vftable[];

void* getVtablehkbBlendingTransitionEffectInternalState()
{
    return hkbBlendingTransitionEffectInternalState_vftable;
}
}   // namespace ns_getVtablehkbBlendingTransitionEffectInternalState

// @f4 0x141de0610  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffectInternalState.h:30
namespace ns_hkbBlendingTransitionEffectInternalState_ctor {
struct hkbBlendingTransitionEffectInternalState;

struct hkbBlendingTransitionEffectInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbBlendingTransitionEffectInternalState_vftable[];

hkbBlendingTransitionEffectInternalState* hkbBlendingTransitionEffectInternalState_ctor(hkbBlendingTransitionEffectInternalState* apArg1)
{
    apArg1->m0 = hkbBlendingTransitionEffectInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbBlendingTransitionEffectInternalState_ctor

// @f4 0x141de0620
namespace ns_hkbBlendingTransitionEffectInternalState_dtor {
class LocalObject;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern LocalObject hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

struct hkbBlendingTransitionEffectInternalState {
    const void* const* vtable;
    uint8_t blockAlloc[0x68];
    hkQsTransformf* m_characterPoseAtBeginningOfTransition_m_data;
    uint32_t m_characterPoseAtBeginningOfTransition_m_size;
    int32_t m_characterPoseAtBeginningOfTransition_m_capacityAndFlags;
};

void hkbBlendingTransitionEffectInternalState_dtor(hkbBlendingTransitionEffectInternalState* object)
{
    object->m_characterPoseAtBeginningOfTransition_m_size = 0;
    if (object->m_characterPoseAtBeginningOfTransition_m_capacityAndFlags >= 0)
    {
        uint32_t entryCount = static_cast<uint32_t>(object->m_characterPoseAtBeginningOfTransition_m_capacityAndFlags) & 0x3fffffffu;
        uint32_t bytes = entryCount * 48;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(object->m_characterPoseAtBeginningOfTransition_m_data, bytes);
    }
    object->m_characterPoseAtBeginningOfTransition_m_data = 0;
    object->m_characterPoseAtBeginningOfTransition_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    object->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hkbBlendingTransitionEffectInternalState_dtor

// @f4 0x141de0690  Havok/behavior/behavior/transitioneffect/blending/hkbBlendingTransitionEffectInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbBlendingTransitionEffectInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x142af9f70  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectInternalStateReflection.cpp:72
extern unsigned char hkbBlendingTransitionEffectInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBlendingTransitionEffectInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBlendingTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbBlendingTransitionEffectInternalStateClass, "hkbBlendingTransitionEffectInternalState", hkReferencedObjectClass_2, 144, 0, 0, 0, 0, hkbBlendingTransitionEffectInternalStateClass_Members, 13, 0, 0, 0, 2);
}

// @f4 0x142af9fe0  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectInternalStateReflection.cpp:52
extern uint64_t hkbTransitionEffectSelfTransitionModeEnum;
extern uint64_t hkbBlendingTransitionEffectInternalStateClass_Members_9_m_enum;

void init_hkbBlendingTransitionEffectInternalStateClass_Members()
{
    hkbBlendingTransitionEffectInternalStateClass_Members_9_m_enum = hkbTransitionEffectSelfTransitionModeEnum;
}

// @f4 0x142af9ff0  Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectInternalStateReflection.cpp:114
namespace ns_init_hkbBlendingTransitionEffectInternalStateTypeInfo {
extern const char* hkbBlendingTransitionEffectInternalStateTypeInfo;
extern const char* hkbBlendingTransitionEffectInternalStateTypeInfo_m_scopedName;
extern void* hkbBlendingTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBlendingTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBlendingTransitionEffectInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbBlendingTransitionEffectInternalStateTypeInfo_m_size;
void* getVtablehkbBlendingTransitionEffectInternalState();
void finishLoadedObjecthkbBlendingTransitionEffectInternalState(void* apObject);
void cleanupLoadedObjecthkbBlendingTransitionEffectInternalState(void* apObject);

void init_hkbBlendingTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbBlendingTransitionEffectInternalState();
	hkbBlendingTransitionEffectInternalStateTypeInfo = "hkbBlendingTransitionEffectInternalState";
	hkbBlendingTransitionEffectInternalStateTypeInfo_m_scopedName = "!hkbBlendingTransitionEffectInternalState";
	hkbBlendingTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBlendingTransitionEffectInternalState;
	hkbBlendingTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBlendingTransitionEffectInternalState;
	hkbBlendingTransitionEffectInternalStateTypeInfo_m_vtable = pType;
	hkbBlendingTransitionEffectInternalStateTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_hkbBlendingTransitionEffectInternalStateTypeInfo
