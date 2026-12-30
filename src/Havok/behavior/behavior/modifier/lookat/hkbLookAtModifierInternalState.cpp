// Functions of Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "havok_base.h"
#include "types/hkbLookAtModifierInternalState.h"

// @f4 0x141fd1ae0  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierInternalState.cpp:16
namespace ns_hkbLookAtModifier_createInternalState {
// src: PC_PDB_2019 0x141fd1ae0 hkbLookAtModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
hkbLookAtModifierInternalState* hkbLookAtModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x30);
  hkbLookAtModifierInternalState* r = 0;
  if (p) r = new (p) hkbLookAtModifierInternalState();
  return r;
}
}   // namespace ns_hkbLookAtModifier_createInternalState

// @f4 0x141fd1b30  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierInternalState.cpp:21
namespace ns_hkbLookAtModifier_getInternalState {
struct hkbLookAtModifier
{
    uint8_t unk00[0xd6];
    uint8_t m_isTargetInsideLimitCone;
    uint8_t unkD7[0xe0 - 0xd7];
    uint8_t unkE0[0x10];
    uint32_t m_lookAtWeight;
};

struct Dest
{
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    uint32_t unk20;
    uint8_t unk24;
};

void hkbLookAtModifier_getInternalState(const hkbLookAtModifier* src, Dest* internalStateOut)
{
    __m128 v = _mm_load_ps((const float*)&src->unkE0[0]);
    _mm_store_ps((float*)&internalStateOut->unk10[0], v);
    internalStateOut->unk20 = src->m_lookAtWeight;
    internalStateOut->unk24 = src->m_isTargetInsideLimitCone;
}
}   // namespace ns_hkbLookAtModifier_getInternalState

// @f4 0x141fd1b60  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierInternalState.cpp:30
namespace ns_hkbLookAtModifier_setInternalState {
struct Source
{
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    uint32_t unk20;
    uint8_t unk24;
};

struct hkbLookAtModifier
{
    uint8_t unk00[0xd6];
    uint8_t m_isTargetInsideLimitCone;
    uint8_t unkD7[0x09];
    uint8_t unkE0[0x10];
    uint32_t m_lookAtWeight;
};

void hkbLookAtModifier_setInternalState(hkbLookAtModifier* dest, Source* internalStateIn)
{
    __m128 v = *(__m128*)&internalStateIn->unk10[0];
    *(__m128*)&dest->unkE0[0] = v;
    dest->m_lookAtWeight = internalStateIn->unk20;
    dest->m_isTargetInsideLimitCone = internalStateIn->unk24;
}
}   // namespace ns_hkbLookAtModifier_setInternalState

// @f4 0x141fd1b80  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierInternalState.h:26
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbLookAtModifierInternalState_vftable[];

Object* hkbLookAtModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbLookAtModifierInternalState_vftable;
    return apArg1;
}

// @f4 0x141fd1ba0  Havok/behavior/behavior/modifier/lookat/hkbLookAtModifierInternalState.h:24
namespace ns_hkbLookAtModifierInternalState_operator_new {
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

void hkbLookAtModifierInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbLookAtModifierInternalState_operator_new
