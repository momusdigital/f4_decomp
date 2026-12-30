// Functions of Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb9d0  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifierInternalState.cpp:16
namespace ns_hkbEventDrivenModifier_createInternalState {
// src: PC_PDB_2019 0x141fcb9d0 hkbEventDrivenModifierInternalState allocation helper (heap blockAlloc + placement construct)
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
class hkbEventDrivenModifierInternalState {
public:
  virtual ~hkbEventDrivenModifierInternalState();
  unsigned int m_memSizeAndRefCount;
  hkbEventDrivenModifierInternalState() : m_memSizeAndRefCount(0xffff0001) {}
};
hkbEventDrivenModifierInternalState* hkbEventDrivenModifier_createInternalState()
{
  char* tls = (char*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
  hkMemoryAllocator* heap = *(hkMemoryAllocator**)(tls + 0x58);
  void* p = heap->blockAlloc(0x18);
  hkbEventDrivenModifierInternalState* r = 0;
  if (p) r = new (p) hkbEventDrivenModifierInternalState();
  return r;
}
}   // namespace ns_hkbEventDrivenModifier_createInternalState

// @f4 0x141fcba20  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifierInternalState.cpp:21
namespace ns_hkbEventDrivenModifier_getInternalState {
// hkbEventDrivenModifier: copies the modifier's one-byte setting at 0x69 into the record's byte at +0x10.
struct hkbEventDrivenModifierRecord
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbEventDrivenModifier
{
    char pad00[0x69];
    unsigned char value;

    void getInternalState(hkbEventDrivenModifierRecord* out) const;
};

void hkbEventDrivenModifier::getInternalState(hkbEventDrivenModifierRecord* internalStateOut) const
{
    internalStateOut->value = value;
}
}   // namespace ns_hkbEventDrivenModifier_getInternalState

// @f4 0x141fcba30  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifierInternalState.cpp:28
namespace ns_hkbEventDrivenModifier_setInternalState {
// hkbEventDrivenModifier: loads the modifier's one-byte setting at 0x69 from the record's byte at +0x10.
struct hkbEventDrivenModifierRecord
{
    char pad00[0x10];
    unsigned char value;
};

struct hkbEventDrivenModifier
{
    char pad00[0x69];
    unsigned char value;

    void setInternalState(const hkbEventDrivenModifierRecord* in);
};

void hkbEventDrivenModifier::setInternalState(const hkbEventDrivenModifierRecord* internalStateIn)
{
    value = internalStateIn->value;
}
}   // namespace ns_hkbEventDrivenModifier_setInternalState

// @f4 0x141fcba40  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifierInternalState.h:26
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbEventDrivenModifierInternalState_vftable[];

Object* hkbEventDrivenModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbEventDrivenModifierInternalState_vftable;
    return apArg1;
}

// @f4 0x141fcba60  Havok/behavior/behavior/modifier/eventdriven/hkbEventDrivenModifierInternalState.h:24
namespace ns_hkbEventDrivenModifierInternalState_operator_new {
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

void hkbEventDrivenModifierInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbEventDrivenModifierInternalState_operator_new
