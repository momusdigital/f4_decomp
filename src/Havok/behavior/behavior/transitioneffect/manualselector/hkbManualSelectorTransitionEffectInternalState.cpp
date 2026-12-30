// Functions of Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffectInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include "fields/hkbManualSelectorTransitionEffect.h"
#include "types/hkbManualSelectorTransitionEffectInternalState.h"

// @f4 0x141fd2ae0  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffectInternalState.cpp:16
namespace ns_hkbManualSelectorTransitionEffect_createInternalState {
// src: PC_PDB_2019 0x141fd2ae0 hkbManualSelectorTransitionEffectInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
hkbManualSelectorTransitionEffectInternalState* hkbManualSelectorTransitionEffect_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbManualSelectorTransitionEffectInternalState* r = 0;
  if (p) r = new (p) hkbManualSelectorTransitionEffectInternalState();
  return r;
}
}   // namespace ns_hkbManualSelectorTransitionEffect_createInternalState

// @f4 0x141fd2b30  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffectInternalState.cpp:21
// src: REASONED 0x141fd2b30
//
// Copies one byte of the source object's state out into the caller's record.
// Neither layout is modelled here, so the two bytes are reached by their offsets.

void hkbManualSelectorTransitionEffect_getInternalState(void* apSource, void* apDest)
{
	unsigned char uValue = ((fields::hkbManualSelectorTransitionEffect *)apSource)->m_currentTransitionEffectIndex;
	*(unsigned char*)((char*)apDest + 0x10) = uValue;
}

// @f4 0x141fd2b50  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffectInternalState.cpp:28
struct Source
{
    uint8_t unk00[0x10];
    uint8_t value;
};

struct Dest
{
    uint8_t unk00[0xc8];
    uint8_t value;
};

void hkbManualSelectorTransitionEffect_setInternalState(Dest* dest, Source* source)
{
    dest->value = source->value;
}

// @f4 0x141fd2b60  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffectInternalState.h:26
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbManualSelectorTransitionEffectInternalState_vftable[];

Object* hkbManualSelectorTransitionEffectInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbManualSelectorTransitionEffectInternalState_vftable;
    return apArg1;
}

// @f4 0x141fd2b80  Havok/behavior/behavior/transitioneffect/manualselector/hkbManualSelectorTransitionEffectInternalState.h:24
namespace ns_hkbManualSelectorTransitionEffectInternalState_operator_new_2 {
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

void hkbManualSelectorTransitionEffectInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbManualSelectorTransitionEffectInternalState_operator_new_2
