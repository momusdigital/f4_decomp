// Functions of Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include "shared/GameObject.h"
#include "shared/Handler.h"
#include "shared/ThreadData.h"
#include "shared/hkObj.h"

// @f4 0x141de5360  Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorInternalStateReflection.cpp:71
namespace ns_finishLoadedObjecthkbManualSelectorGeneratorInternalState {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbManualSelectorGeneratorInternalState_vftable;

void finishLoadedObjecthkbManualSelectorGeneratorInternalState(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbManualSelectorGeneratorInternalState_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbManualSelectorGeneratorInternalState

// @f4 0x141de5380  Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorInternalStateReflection.cpp:77
namespace ns_cleanupLoadedObjecthkbManualSelectorGeneratorInternalState {
// Same code as 0x14174c600 (matched). Original name unknown.

struct hkbManualSelectorGeneratorInternalState;

struct hkbManualSelectorGeneratorInternalState
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorGeneratorInternalState(hkbManualSelectorGeneratorInternalState* p)
{
    p->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbManualSelectorGeneratorInternalState

// @f4 0x141de5390  Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorInternalStateReflection.cpp:81
extern unsigned char hkbManualSelectorGeneratorInternalState_vftable[];

void* getVtablehkbManualSelectorGeneratorInternalState()
{
    return hkbManualSelectorGeneratorInternalState_vftable;
}

// @f4 0x141de53a0  Havok/common/base/container/array/hkarray.h:327
namespace ns_hkArray_ctor_ActiveTransitionInfo {
struct Obj
{
    void* hkArray_ctor_ActiveTransitionInfo();
};

void* Obj::hkArray_ctor_ActiveTransitionInfo()
{
    return this;
}
}   // namespace ns_hkArray_ctor_ActiveTransitionInfo

// @f4 0x141de53b0  Havok/common/base/container/array/hkarray.h:291
namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_ctor {
struct Obj
{
    void* hkArrayBase_hkbStateMachine_ActiveTransitionInfo_ctor();
};

void* Obj::hkArrayBase_hkbStateMachine_ActiveTransitionInfo_ctor()
{
    return this;
}
}   // namespace ns_hkArrayBase_hkbStateMachine_ActiveTransitionInfo_ctor

// @f4 0x141de53c0  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGeneratorInternalState.h:30
namespace ns_hkbManualSelectorGeneratorInternalState_ctor {
struct hkbManualSelectorGeneratorInternalState;

struct hkbManualSelectorGeneratorInternalState
{
    void* m0; // +0x0
};

extern unsigned char hkbManualSelectorGeneratorInternalState_vftable[];

hkbManualSelectorGeneratorInternalState* hkbManualSelectorGeneratorInternalState_ctor(hkbManualSelectorGeneratorInternalState* apArg1)
{
    apArg1->m0 = hkbManualSelectorGeneratorInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbManualSelectorGeneratorInternalState_ctor

// @f4 0x141de53d0
namespace ns_hkbManualSelectorGeneratorInternalState_dtor {
class Object;

struct ActiveTransitionInfo {
    uint64_t m_transitionEffect;
    uint64_t m_transitionEffectInternalStateInfo;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct hkbManualSelectorGeneratorInternalState {
    void* vptr;
    uint64_t unk08;
    uint64_t unk10;
    ActiveTransitionInfo* m_activeTransitions_m_data;
    uint32_t m_activeTransitions_m_size;
    uint32_t m_activeTransitions_m_capacityAndFlags;
};

class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t byteSize);
};

extern Object hkContainerHeapAllocator_s_alloc;
extern char hkBaseObject_vftable;

void hkbStateMachine_ActiveTransitionInfo_dtor(ActiveTransitionInfo* item);

static inline hkMemoryAllocator* Allocator()
{
    return reinterpret_cast<hkMemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkbManualSelectorGeneratorInternalState_dtor(hkbManualSelectorGeneratorInternalState* array)
{
    ActiveTransitionInfo* items = array->m_activeTransitions_m_data;
    for (int index = (int)array->m_activeTransitions_m_size - 1; index >= 0; --index) {
        hkbStateMachine_ActiveTransitionInfo_dtor(&items[index]);
    }
    uint32_t capacity = array->m_activeTransitions_m_capacityAndFlags;
    array->m_activeTransitions_m_size = 0;
    if ((int)capacity >= 0)
        Allocator()->bufFree(array->m_activeTransitions_m_data, (capacity & 0x3fffffff) * 40);
    array->m_activeTransitions_m_data = 0;
    (&array->m_activeTransitions_m_capacityAndFlags)[0] = 0x80000000;
    array->vptr = &hkBaseObject_vftable;
}
}   // namespace ns_hkbManualSelectorGeneratorInternalState_dtor

// @f4 0x141de5470  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGeneratorInternalState.h:24
namespace ns_hkbManualSelectorGeneratorInternalState_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

void hkbManualSelectorGeneratorInternalState_operator_delete(GameObject* p, uint64_t nbytes)
{
    uint16_t stored = p->storedIndex;
    if (stored != 0xffff)
        nbytes = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(p, (unsigned int)nbytes);
}
}   // namespace ns_hkbManualSelectorGeneratorInternalState_operator_delete

// @f4 0x141de54c0
namespace ns_hkbManualSelectorGeneratorInternalState_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbManualSelectorGeneratorInternalState_dtor(void* self);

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
    hkbManualSelectorGeneratorInternalState_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbManualSelectorGeneratorInternalState_scalar_deleting_dtor

// @f4 0x142afdac0  Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorInternalStateReflection.cpp:61
extern unsigned char hkbManualSelectorGeneratorInternalStateClass_Members[];
extern unsigned char hkbManualSelectorGeneratorInternalStateClass[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbManualSelectorGeneratorInternalStateClass()
{
    hkClass_ctor(hkbManualSelectorGeneratorInternalStateClass, "hkbManualSelectorGeneratorInternalState", hkReferencedObjectClass_2, 40, 0, 0, 0, 0, hkbManualSelectorGeneratorInternalStateClass_Members, 3, 0, 0, 0, 0);
}

// @f4 0x142afdb30  Havok/behavior/behavior/classes/reflections/hkbManualSelectorGeneratorInternalStateReflection.cpp:103
namespace ns_init_hkbManualSelectorGeneratorInternalStateTypeInfo {
extern uint64_t hkbManualSelectorGeneratorInternalStateTypeInfo_m_size;
extern const char* hkbManualSelectorGeneratorInternalStateTypeInfo;
extern void* hkbManualSelectorGeneratorInternalStateTypeInfo_m_vtable;
extern const char* hkbManualSelectorGeneratorInternalStateTypeInfo_m_scopedName;
extern void (*hkbManualSelectorGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbManualSelectorGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();

void* getVtablehkbManualSelectorGeneratorInternalState();
void finishLoadedObjecthkbManualSelectorGeneratorInternalState();
void cleanupLoadedObjecthkbManualSelectorGeneratorInternalState();

// Fills a global class descriptor record.
void init_hkbManualSelectorGeneratorInternalStateTypeInfo()
{
    void* parent = getVtablehkbManualSelectorGeneratorInternalState();
    hkbManualSelectorGeneratorInternalStateTypeInfo_m_size = 0x28;
    hkbManualSelectorGeneratorInternalStateTypeInfo = "hkbManualSelectorGeneratorInternalState";
    hkbManualSelectorGeneratorInternalStateTypeInfo_m_scopedName = "!hkbManualSelectorGeneratorInternalState";
    hkbManualSelectorGeneratorInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbManualSelectorGeneratorInternalState;
    hkbManualSelectorGeneratorInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbManualSelectorGeneratorInternalState;
    hkbManualSelectorGeneratorInternalStateTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkbManualSelectorGeneratorInternalStateTypeInfo
