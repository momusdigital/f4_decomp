// Functions of Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141fca370  Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierInternalState.cpp:16
extern void* (__stdcall *imp_TlsGetValue)(unsigned long index);   // TlsGetValue import slot
extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index





class hkbComputeDirectionModifierInternalState : public hkReferencedObject
{
public:
    float m_groundAngleOut;
    float m_upAngleOut;
    float m_verticalOffset;
    char pad[0x30 - 0x1c];
};

class hkbModifier : public hkReferencedObject
{
public:
    virtual hkReferencedObject* createInternalState();
    char pad[0x60 - 0x10];
};

class hkbComputeDirectionModifier : public hkbModifier
{
public:
    virtual hkReferencedObject* createInternalState();
    char data[0xa0 - 0x60];
};

// src: PC_PDB_2019 0x141fca370
hkReferencedObject* hkbComputeDirectionModifier::createInternalState()
{
    return new hkbComputeDirectionModifierInternalState();
}

// @f4 0x141fca3c0  Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierInternalState.cpp:21
namespace ns_hkbComputeDirectionModifier_getInternalState {
struct hkbComputeDirectionModifier
{
    uint8_t unknown000[0x70];
    __m128 unknown070;
    uint32_t m_groundAngleOut;
    uint32_t m_upAngleOut;
    uint8_t unknown088[0x9];
    uint8_t m_computedOutput;
};

struct Destination
{
    uint8_t unknown000[0x10];
    __m128 unknown010;
    uint32_t unknown020;
    uint32_t unknown024;
    uint8_t unknown028;
};

void hkbComputeDirectionModifier_getInternalState(const hkbComputeDirectionModifier* source, Destination* internalStateOut)
{
    internalStateOut->unknown010 = source->unknown070;
    internalStateOut->unknown020 = source->m_groundAngleOut;
    internalStateOut->unknown024 = source->m_upAngleOut;
    internalStateOut->unknown028 = source->m_computedOutput;
}
}   // namespace ns_hkbComputeDirectionModifier_getInternalState

// @f4 0x141fca3f0  Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierInternalState.cpp:31
namespace ns_hkbComputeDirectionModifier_setInternalState {
struct Source
{
    uint8_t unk00[0x10];
    uint8_t vec10[0x10];
    uint32_t unk20;
    uint32_t unk24;
    uint8_t unk28;
};

struct hkbComputeDirectionModifier
{
    uint8_t unk00[0x70];
    uint8_t vec70[0x10];
    uint32_t m_groundAngleOut;
    uint32_t m_upAngleOut;
    uint8_t unk88[9];
    uint8_t m_computedOutput;
};

void hkbComputeDirectionModifier_setInternalState(hkbComputeDirectionModifier* dest, Source* internalStateIn)
{
    __m128 vec = _mm_load_ps((const float*)&internalStateIn->vec10[0]);
    _mm_store_ps((float*)&dest->vec70[0], vec);
    dest->m_groundAngleOut = internalStateIn->unk20;
    dest->m_upAngleOut = internalStateIn->unk24;
    dest->m_computedOutput = internalStateIn->unk28;
}
}   // namespace ns_hkbComputeDirectionModifier_setInternalState

// @f4 0x141fca420  Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierInternalState.h:26
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbComputeDirectionModifierInternalState_vftable[];

Object* hkbComputeDirectionModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbComputeDirectionModifierInternalState_vftable;
    return apArg1;
}

// @f4 0x141fca440  Havok/behavior/behavior/modifier/computedirection/hkbComputeDirectionModifierInternalState.h:24
namespace ns_hkbComputeDirectionModifierInternalState_operator_new_2 {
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

void hkbComputeDirectionModifierInternalState_operator_new_2(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbComputeDirectionModifierInternalState_operator_new_2
