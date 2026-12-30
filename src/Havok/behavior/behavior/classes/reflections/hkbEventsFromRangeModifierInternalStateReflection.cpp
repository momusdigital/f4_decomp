// Functions of Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"

// @f4 0x141de3230  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierInternalStateReflection.cpp:69
namespace ns_finishLoadedObjecthkbEventsFromRangeModifierInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbEventsFromRangeModifierInternalState_vftable;

void finishLoadedObjecthkbEventsFromRangeModifierInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbEventsFromRangeModifierInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbEventsFromRangeModifierInternalState

// @f4 0x141de3250  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierInternalStateReflection.cpp:75
namespace ns_cleanupLoadedObjecthkbEventsFromRangeModifierInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbEventsFromRangeModifierInternalState;

struct hkbEventsFromRangeModifierInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventsFromRangeModifierInternalState(hkbEventsFromRangeModifierInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventsFromRangeModifierInternalState

// @f4 0x141de3260  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierInternalStateReflection.cpp:79
extern unsigned char hkbEventsFromRangeModifierInternalState_vftable[];

void* getVtablehkbEventsFromRangeModifierInternalState()
{
    return hkbEventsFromRangeModifierInternalState_vftable;
}

// @f4 0x141de3270  Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifierInternalState.h:30
namespace ns_hkbEventsFromRangeModifierInternalState_ctor {
struct hkbEventsFromRangeModifierInternalState;

struct hkbEventsFromRangeModifierInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbEventsFromRangeModifierInternalState_vftable[];

hkbEventsFromRangeModifierInternalState* hkbEventsFromRangeModifierInternalState_ctor(hkbEventsFromRangeModifierInternalState* apArg1)
{
    apArg1->m0 = hkbEventsFromRangeModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbEventsFromRangeModifierInternalState_ctor

// @f4 0x141de3280
namespace ns_hkbEventsFromRangeModifierInternalState_dtor {
class Object;

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

class hkBool;
struct hkbEventsFromRangeModifierInternalState {
    const void* const* vtable;
    uint64_t unk08;
    hkBool* m_wasActiveInPreviousFrame_m_data;
    uint32_t m_wasActiveInPreviousFrame_m_size;
    int32_t m_wasActiveInPreviousFrame_m_capacityAndFlags;
};

void hkbEventsFromRangeModifierInternalState_dtor(hkbEventsFromRangeModifierInternalState* buffer)
{
    int32_t count = buffer->m_wasActiveInPreviousFrame_m_capacityAndFlags;
    buffer->m_wasActiveInPreviousFrame_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count) & 0x3fffffffu;
        hkMemoryAllocator* allocator = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->bufFree(buffer->m_wasActiveInPreviousFrame_m_data, bytes);
    }
    buffer->m_wasActiveInPreviousFrame_m_data = 0;
    buffer->m_wasActiveInPreviousFrame_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    buffer->vtable = reinterpret_cast<const void* const*>(&hkBaseObject_vftable);
}
}   // namespace ns_hkbEventsFromRangeModifierInternalState_dtor

// @f4 0x141de32f0  Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifierInternalState.h:24
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbEventsFromRangeModifierInternalState_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}

// @f4 0x142afbf60  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierInternalStateReflection.cpp:59
extern unsigned char hkbEventsFromRangeModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventsFromRangeModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventsFromRangeModifierInternalStateClass()
{
    hkClass_ctor(hkbEventsFromRangeModifierInternalStateClass, "hkbEventsFromRangeModifierInternalState", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbEventsFromRangeModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}

// @f4 0x142afbfd0  Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierInternalStateReflection.cpp:101
namespace ns_init_hkbEventsFromRangeModifierInternalStateTypeInfo {
extern const char* hkbEventsFromRangeModifierInternalStateTypeInfo;
extern const char* hkbEventsFromRangeModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbEventsFromRangeModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbEventsFromRangeModifierInternalStateTypeInfo_m_size;
void* getVtablehkbEventsFromRangeModifierInternalState();
void finishLoadedObjecthkbEventsFromRangeModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbEventsFromRangeModifierInternalState(void* apObject);

void init_hkbEventsFromRangeModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEventsFromRangeModifierInternalState();
	hkbEventsFromRangeModifierInternalStateTypeInfo = "hkbEventsFromRangeModifierInternalState";
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_scopedName = "!hkbEventsFromRangeModifierInternalState";
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventsFromRangeModifierInternalState;
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventsFromRangeModifierInternalState;
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_vtable = pType;
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbEventsFromRangeModifierInternalStateTypeInfo
