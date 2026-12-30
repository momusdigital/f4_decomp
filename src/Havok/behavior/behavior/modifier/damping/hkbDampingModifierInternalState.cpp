// Functions of Havok/behavior/behavior/modifier/damping/hkbDampingModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb0b0  Havok/behavior/behavior/modifier/damping/hkbDampingModifierInternalState.cpp:16
namespace ns_hkbDampingModifier_createInternalState {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint8_t hkbDampingModifierInternalState_vftable;
extern void* imp_TlsGetValue;

struct ThreadData
{
    uint64_t unk00[11];
    void* allocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* (*allocate)(void* allocator, uint32_t size);
};

struct State
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
};

void* hkbDampingModifier_createInternalState()
{
    uint32_t tlsIndex = hkMemoryRouter_s_memoryRouter;
    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(tlsIndex);
    ThreadData* threadData = (ThreadData*)tls;
    AllocatorVtable* vtable = *(AllocatorVtable**)threadData->allocator;
    void* memory = vtable->allocate(threadData->allocator, 0x50);
    if (memory != 0) {
        State* state = (State*)memory;
        state->unk08 = 0xffff0001;
        state->vtable = &hkbDampingModifierInternalState_vftable;
        return memory;
    }
    return memory;
}
}   // namespace ns_hkbDampingModifier_createInternalState

// @f4 0x141fcb100  Havok/behavior/behavior/modifier/damping/hkbDampingModifierInternalState.cpp:21
struct Source
{
    uint8_t unknown000[0x6c];
    uint32_t unknown06c;
    uint8_t unknown070[0x10];
    __m128 unknown080;
    __m128 unknown090;
    __m128 unknown0a0;
    uint32_t unknown0b0;
    uint32_t unknown0b4;
};

struct Destination
{
    uint8_t unknown000[0x10];
    __m128 unknown010;
    __m128 unknown020;
    __m128 unknown030;
    uint32_t unknown040;
    uint32_t unknown044;
    uint32_t unknown048;
};

void hkbDampingModifier_getInternalState(const Source* source, Destination* destination)
{
    destination->unknown010 = source->unknown080;
    destination->unknown020 = source->unknown090;
    destination->unknown030 = source->unknown0a0;
    destination->unknown040 = source->unknown06c;
    destination->unknown044 = source->unknown0b0;
    destination->unknown048 = source->unknown0b4;
}

// @f4 0x141fcb140  Havok/behavior/behavior/modifier/damping/hkbDampingModifierInternalState.cpp:33
struct SourceData
{
    uint8_t unk00[0x10];
    uint8_t block10[0x10];
    uint8_t block20[0x10];
    uint8_t block30[0x10];
    uint32_t value40;
    uint32_t value44;
    uint32_t value48;
};

struct DestData
{
    uint8_t unk00[0x6c];
    uint32_t value6c;
    uint8_t unk70[0x10];
    uint8_t block80[0x10];
    uint8_t block90[0x10];
    uint8_t blockA0[0x10];
    uint32_t valueB0;
    uint32_t valueB4;
};

void hkbDampingModifier_setInternalState(DestData* dest, const SourceData* src)
{
    __m128 a = *(__m128*)src->block10;
    *(__m128*)dest->block80 = a;
    __m128 b = *(__m128*)src->block20;
    *(__m128*)dest->block90 = b;
    __m128 c = *(__m128*)src->block30;
    *(__m128*)dest->blockA0 = c;
    dest->value6c = src->value40;
    dest->valueB0 = src->value44;
    dest->valueB4 = src->value48;
}

// @f4 0x141fcb180  Havok/behavior/behavior/modifier/damping/hkbDampingModifierInternalState.h:26
namespace ns_hkbDampingModifierInternalState_ctor {
struct hkbDampingModifierInternalState;

struct hkbDampingModifierInternalState
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
};

extern unsigned char hkbDampingModifierInternalState_vftable[];

hkbDampingModifierInternalState* hkbDampingModifierInternalState_ctor(hkbDampingModifierInternalState* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkbDampingModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbDampingModifierInternalState_ctor

// @f4 0x141fcb1a0  Havok/behavior/behavior/modifier/damping/hkbDampingModifierInternalState.h:24
namespace ns_hkbDampingModifierInternalState_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class hkMemoryAllocator
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    hkMemoryAllocator* handler;
};

void hkbDampingModifierInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbDampingModifierInternalState_operator_new
