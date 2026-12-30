// Functions of Havok/behavior/behavior/modifier/delayed/hkbDelayedModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcb2a0  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifierInternalState.cpp:16
namespace ns_hkbDelayedModifier_createInternalState {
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


class hkbDelayedModifierInternalState : public hkReferencedObject
{
public:
    hkbDelayedModifierInternalState()
    {
    }

    unsigned char m_padding10_18[0x18 - 0x10];
};

class hkbDelayedModifier
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcb2a0
hkReferencedObject* hkbDelayedModifier::createInternalState()
{
    hkbDelayedModifierInternalState* state = new hkbDelayedModifierInternalState();
    return state;
}
}   // namespace ns_hkbDelayedModifier_createInternalState

// @f4 0x141fcb2f0  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifierInternalState.cpp:21
namespace ns_hkbDelayedModifier_getInternalState {
struct hkbDelayedModifier
{
    uint8_t unk00[0x68];
    uint32_t value;
    uint8_t flag;
};

struct Dest
{
    uint8_t unk00[0x10];
    uint32_t value;
    uint8_t flag;
};

void hkbDelayedModifier_getInternalState(const hkbDelayedModifier* source, Dest* internalStateOut)
{
    internalStateOut->value = source->value;
    internalStateOut->flag = source->flag;
}
}   // namespace ns_hkbDelayedModifier_getInternalState

// @f4 0x141fcb310  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifierInternalState.cpp:29
namespace ns_hkbDelayedModifier_setInternalState {
struct Source
{
    uint8_t unk00[0x10];
    uint32_t value;
    uint8_t flag;
};

struct hkbDelayedModifier
{
    uint8_t unk00[0x68];
    uint32_t m_secondsElapsed;
    uint8_t m_isActive;
};

void hkbDelayedModifier_setInternalState(hkbDelayedModifier* dest, const Source* internalStateIn)
{
    dest->m_secondsElapsed = internalStateIn->value;
    dest->m_isActive = internalStateIn->flag;
}
}   // namespace ns_hkbDelayedModifier_setInternalState

// @f4 0x141fcb320  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifierInternalState.h:26
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbDelayedModifierInternalState_vftable[];

Object* hkbDelayedModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbDelayedModifierInternalState_vftable;
    return apArg1;
}

// @f4 0x141fcb340  Havok/behavior/behavior/modifier/delayed/hkbDelayedModifierInternalState.h:24
namespace ns_hkbDelayedModifierInternalState_operator_new {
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

void hkbDelayedModifierInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbDelayedModifierInternalState_operator_new
