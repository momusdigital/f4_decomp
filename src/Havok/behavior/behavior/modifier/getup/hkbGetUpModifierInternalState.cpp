// Functions of Havok/behavior/behavior/modifier/getup/hkbGetUpModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "fields/hkbGetUpModifier.h"

// @f4 0x141fcbe60  Havok/behavior/behavior/modifier/getup/hkbGetUpModifierInternalState.cpp:16
namespace ns_hkbGetUpModifier_createInternalState {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* allocate(int numBytes);
};

class hkThreadMemory
{
public:
    unsigned char m_padding00_58[0x58];
    hkMemoryAllocator* m_allocator;
};

inline void* hkMalloc(int numBytes)
{
    hkThreadMemory* threadMemory = reinterpret_cast<hkThreadMemory*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return threadMemory->m_allocator->allocate(numBytes);
}


class hkbGetUpModifierInternalState : public hkReferencedObject
{
public:
    hkbGetUpModifierInternalState()
    {
    }

    unsigned char m_padding10_20[0x20 - 0x10];
};

class hkbGetUpModifier
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcbe60
hkReferencedObject* hkbGetUpModifier::createInternalState()
{
    hkbGetUpModifierInternalState* state = new hkbGetUpModifierInternalState();
    return state;
}
}   // namespace ns_hkbGetUpModifier_createInternalState

// @f4 0x141fcbeb0  Havok/behavior/behavior/modifier/getup/hkbGetUpModifierInternalState.cpp:21
void hkbGetUpModifier_getInternalState(int64_t self,int64_t internalStateOut)
{
  *(uint32_t *)(internalStateOut + 0x10) = *(uint32_t *)&((fields::hkbGetUpModifier *)self)->m_timeSinceBegin;
  *(uint32_t *)(internalStateOut + 0x14) = *(uint32_t *)&((fields::hkbGetUpModifier *)self)->m_timeStep;
  *(uint8_t *)(internalStateOut + 0x18) = *(uint8_t *)&((fields::hkbGetUpModifier *)self)->m_initNextModify_m_bool;
  return;
}

// @f4 0x141fcbee0  Havok/behavior/behavior/modifier/getup/hkbGetUpModifierInternalState.cpp:30
void hkbGetUpModifier_setInternalState(int64_t self,int64_t internalStateIn)
{
  *(uint32_t *)&((fields::hkbGetUpModifier *)self)->m_timeSinceBegin = *(uint32_t *)(internalStateIn + 0x10);
  *(uint32_t *)&((fields::hkbGetUpModifier *)self)->m_timeStep = *(uint32_t *)(internalStateIn + 0x14);
  *(uint8_t *)&((fields::hkbGetUpModifier *)self)->m_initNextModify_m_bool = *(uint8_t *)(internalStateIn + 0x18);
  return;
}

// @f4 0x141fcbf00  Havok/behavior/behavior/modifier/getup/hkbGetUpModifierInternalState.h:26
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbGetUpModifierInternalState_vftable[];

Object* hkbGetUpModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbGetUpModifierInternalState_vftable;
    return apArg1;
}

// @f4 0x141fcbf20  Havok/behavior/behavior/modifier/getup/hkbGetUpModifierInternalState.h:24
namespace ns_hkbGetUpModifierInternalState_operator_new {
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

void hkbGetUpModifierInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbGetUpModifierInternalState_operator_new
