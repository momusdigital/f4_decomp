// Functions of Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fd4490  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifierInternalState.cpp:16
namespace ns_hkbTransformVectorModifier_createInternalState {
// src: PC_PDB_2019 0x141fd4490 hkbTransformVectorModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkbTransformVectorModifierInternalState {
public:
  virtual ~hkbTransformVectorModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbTransformVectorModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbTransformVectorModifierInternalState* hkbTransformVectorModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x20);
  hkbTransformVectorModifierInternalState* r = 0;
  if (p) r = new (p) hkbTransformVectorModifierInternalState();
  return r;
}
}   // namespace ns_hkbTransformVectorModifier_createInternalState

// @f4 0x141fd44e0  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifierInternalState.cpp:21
struct Source
{
    uint8_t unk00[0x90];
    __m128 value;
};

struct Dest
{
    uint8_t unk00[0x10];
    __m128 value;
};

void hkbTransformVectorModifier_getInternalState(Source* src, Dest* dst)
{
    dst->value = src->value;
}

// @f4 0x141fd4500  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifierInternalState.cpp:28
struct Target
{
    uint8_t unk00[0x90];
    __m128 value;
};

void hkbTransformVectorModifier_setInternalState(Target* target, const uint8_t* source)
{
    target->value = *reinterpret_cast<const __m128*>(source + 0x10);
}

// @f4 0x141fd4510  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifierInternalState.h:26
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbTransformVectorModifierInternalState_vftable[];

Object* hkbTransformVectorModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbTransformVectorModifierInternalState_vftable;
    return apArg1;
}

// @f4 0x141fd4530  Havok/behavior/behavior/modifier/transformvector/hkbTransformVectorModifierInternalState.h:24
namespace ns_hkbTransformVectorModifierInternalState_operator_new {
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

void hkbTransformVectorModifierInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbTransformVectorModifierInternalState_operator_new
