// Functions of Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141fcab50  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierInternalState.cpp:16
namespace ns_hkbComputeRotationToTargetModifier_createInternalState {
// src: PC_PDB_2019 0x141fcab50 hkbComputeRotationToTargetModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkbComputeRotationToTargetModifierInternalState {
public:
  virtual ~hkbComputeRotationToTargetModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbComputeRotationToTargetModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbComputeRotationToTargetModifierInternalState* hkbComputeRotationToTargetModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x20);
  hkbComputeRotationToTargetModifierInternalState* r = 0;
  if (p) r = new (p) hkbComputeRotationToTargetModifierInternalState();
  return r;
}
}   // namespace ns_hkbComputeRotationToTargetModifier_createInternalState

// @f4 0x141fcaba0  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierInternalState.cpp:21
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

void hkbComputeRotationToTargetModifier_getInternalState(Source* src, Dest* dst)
{
    dst->value = src->value;
}

// @f4 0x141fcabb0  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierInternalState.cpp:28


// The internal state of the rotation-to-target modifier: the reference-counted base, then the
// rotation the modifier publishes.
class hkbComputeRotationToTargetModifierInternalState : public hkReferencedObject {
public:
    hkQuaternionf m_rotationOut;   // +0x10
};

class hkbComputeRotationToTargetModifier {
public:
    virtual void setInternalState(hkReferencedObject const& internalStateIn);

private:
    unsigned char m_modifierState[0x58];
    hkQuaternionf m_rotationOut;   // +0x60
};

// src: PC_PDB_2019 0x141fcabb0
void hkbComputeRotationToTargetModifier::setInternalState(hkReferencedObject const& internalStateIn)
{
    const hkbComputeRotationToTargetModifierInternalState& state =
        static_cast<const hkbComputeRotationToTargetModifierInternalState&>(internalStateIn);
    *(__m128*)&m_rotationOut = *(__m128*)&state.m_rotationOut;
}

// @f4 0x141fcabc0  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierInternalState.h:26
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbComputeRotationToTargetModifierInternalState_vftable[];

Object* hkbComputeRotationToTargetModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbComputeRotationToTargetModifierInternalState_vftable;
    return apArg1;
}

// @f4 0x141fcabe0  Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierInternalState.h:24
namespace ns_hkbComputeRotationToTargetModifierInternalState_operator_new_2 {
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

void hkbComputeRotationToTargetModifierInternalState_operator_new_2(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbComputeRotationToTargetModifierInternalState_operator_new_2
