// Functions of Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fcaa90  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifierInternalState.cpp:16
namespace ns_hkbComputeRotationFromAxisAngleModifier_createInternalState {
extern "C" unsigned long hkMemoryRouter_s_memoryRouter;
extern "C" void* (__stdcall *imp_TlsGetValue)(unsigned long);
extern "C" char hkbComputeRotationFromAxisAngleModifierInternalState_vftable;

struct hkMemoryAllocator
{
    virtual void* vf0();
    virtual void* allocate(unsigned int size);
};

struct ThreadData
{
    char m_padding[0x58];
    hkMemoryAllocator* m_allocator;
};

struct InternalState
{
    void* m_vtable;
    unsigned int m_flags;
};

class hkbComputeRotationFromAxisAngleModifier
{
public:
    virtual void* createInternalState();
};

// src: PC_PDB_2019 0x141fcaa90
void* hkbComputeRotationFromAxisAngleModifier::createInternalState()
{
    ThreadData* data = (ThreadData*)imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* state = data->m_allocator->allocate(0x20);
    if (state)
    {
        ((InternalState*)state)->m_flags = 0xffff0001;
        ((InternalState*)state)->m_vtable = &hkbComputeRotationFromAxisAngleModifierInternalState_vftable;
        return state;
    }
    return state;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifier_createInternalState

// @f4 0x141fcaae0  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifierInternalState.cpp:21
struct Source
{
    uint8_t unk00[0x60];
    __m128 value;
};

struct Dest
{
    uint8_t unk00[0x10];
    __m128 value;
};

void hkbComputeRotationFromAxisAngleModifier_getInternalState(Source* src, Dest* dst)
{
    dst->value = src->value;
}

// @f4 0x141fcaaf0  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifierInternalState.cpp:28
struct Target
{
    uint8_t unk00[0x60];
    __m128 value;
};

void hkbComputeRotationFromAxisAngleModifier_setInternalState(Target* target, const uint8_t* source)
{
    target->value = *reinterpret_cast<const __m128*>(source + 0x10);
}

// @f4 0x141fcab00  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifierInternalState.h:26
namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_ctor {
struct hkbComputeRotationFromAxisAngleModifierInternalState;

struct hkbComputeRotationFromAxisAngleModifierInternalState
{
    void* m0; // +0x0
    unsigned int m_memSizeAndRefCount; // +0x8
};

extern unsigned char hkbComputeRotationFromAxisAngleModifierInternalState_vftable[];

hkbComputeRotationFromAxisAngleModifierInternalState* hkbComputeRotationFromAxisAngleModifierInternalState_ctor(hkbComputeRotationFromAxisAngleModifierInternalState* apArg1)
{
    apArg1->m_memSizeAndRefCount = 0xffff0001;
    apArg1->m0 = hkbComputeRotationFromAxisAngleModifierInternalState_vftable;
    return apArg1;
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_ctor

// @f4 0x141fcab20  Havok/behavior/behavior/modifier/computerotationfromaxisangle/hkbComputeRotationFromAxisAngleModifierInternalState.h:24
namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_operator_new_2 {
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

void hkbComputeRotationFromAxisAngleModifierInternalState_operator_new_2(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbComputeRotationFromAxisAngleModifierInternalState_operator_new_2
