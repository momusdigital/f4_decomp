// Functions of Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "havok_base.h"

// @f4 0x141fca0c0  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifierInternalState.cpp:16
namespace ns_hkbCombineTransformsModifier_createInternalState {
// src: PC_PDB_2019 0x141fca0c0 hkbCombineTransformsModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkbCombineTransformsModifierInternalState {
public:
  virtual ~hkbCombineTransformsModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbCombineTransformsModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbCombineTransformsModifierInternalState* hkbCombineTransformsModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x30);
  hkbCombineTransformsModifierInternalState* r = 0;
  if (p) r = new (p) hkbCombineTransformsModifierInternalState();
  return r;
}
}   // namespace ns_hkbCombineTransformsModifier_createInternalState

// @f4 0x141fca110  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifierInternalState.cpp:21
namespace ns_hkbCombineTransformsModifier_getInternalState {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkbCombineTransformsModifier
{
    uint8_t unknown000[0x60];
    __m128 translationOut;
    __m128 rotationOut;
};

struct hkReferencedObject
{
    uint8_t unknown000[0x10];
    __m128 translationOut;
    __m128 rotationOut;
};

void hkbCombineTransformsModifier_getInternalState(const hkbCombineTransformsModifier *object, hkReferencedObject &internalStateOut)
{
    internalStateOut.translationOut = object->translationOut;
    internalStateOut.rotationOut = object->rotationOut;
}
}   // namespace ns_hkbCombineTransformsModifier_getInternalState

// @f4 0x141fca130  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifierInternalState.cpp:29
namespace ns_hkbCombineTransformsModifier_setInternalState {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


class hkbCombineTransformsModifier
{
public:
    uint8_t unknown000[0x60];
    __m128 m_translationOut;
    __m128 m_rotationOut;
};

void hkbCombineTransformsModifier_setInternalState(hkbCombineTransformsModifier *object, const hkReferencedObject &internalStateIn)
{
    object->m_translationOut = *(__m128 *)((const uint8_t *)&internalStateIn + 0x10);
    object->m_rotationOut = *(__m128 *)((const uint8_t *)&internalStateIn + 0x20);
}
}   // namespace ns_hkbCombineTransformsModifier_setInternalState

// @f4 0x141fca150  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifierInternalState.h:26
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbCombineTransformsModifierInternalState_vftable[];

Object* hkbCombineTransformsModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbCombineTransformsModifierInternalState_vftable;
    return apArg1;
}

// @f4 0x141fca170  Havok/behavior/behavior/modifier/combinetransforms/hkbCombineTransformsModifierInternalState.h:24
namespace ns_hkbCombineTransformsModifierInternalState_operator_new_2 {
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

void hkbCombineTransformsModifierInternalState_operator_new_2(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbCombineTransformsModifierInternalState_operator_new_2
