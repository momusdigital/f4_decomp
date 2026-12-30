// Functions of Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGeneratorInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <cstdint>
#include "havok_base.h"
#include "fields/hkbPoseMatchingGenerator.h"

// @f4 0x1419bd960  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGeneratorInternalState.cpp:16
namespace ns_hkbPoseMatchingGenerator_createInternalState {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkbPoseMatchingGeneratorInternalState_vftable;

struct ThreadContext
{
    uint64_t unk00[11];
    void* allocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* (*unk08)(void* allocator, uint32_t size);
};

struct State
{
    void* vtable;
    uint32_t flags;
};

void* hkbPoseMatchingGenerator_createInternalState()
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    ThreadContext* context = (ThreadContext*)tls;
    AllocatorVtable* vtable = *(AllocatorVtable**)context->allocator;
    State* state = (State*)vtable->unk08(context->allocator, 0x28);
    if (state != 0)
    {
        state->flags = 0xffff0001;
        state->vtable = &hkbPoseMatchingGeneratorInternalState_vftable;
        return state;
    }
    return 0;
}
}   // namespace ns_hkbPoseMatchingGenerator_createInternalState

// @f4 0x1419bd9b0  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGeneratorInternalState.cpp:21
void hkbPoseMatchingGenerator_getInternalState(int64_t self,int64_t internalStateOut)
{
  *(uint32_t *)(internalStateOut + 0x10) = *(uint32_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_currentMatch;
  *(uint32_t *)(internalStateOut + 0x14) = *(uint32_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_bestMatch;
  *(uint32_t *)(internalStateOut + 0x18) = *(uint32_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_timeSinceBetterMatch;
  *(uint32_t *)(internalStateOut + 0x1c) = *(uint32_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_error;
  *(uint8_t *)(internalStateOut + 0x20) = *(uint8_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_resetCurrentMatchLocalTime_m_bool;
  return;
}

// @f4 0x1419bd9f0  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGeneratorInternalState.cpp:32
void hkbPoseMatchingGenerator_setInternalState(int64_t self,int64_t internalStateIn)
{
  *(uint32_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_currentMatch = *(uint32_t *)(internalStateIn + 0x10);
  *(uint32_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_bestMatch = *(uint32_t *)(internalStateIn + 0x14);
  *(uint32_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_timeSinceBetterMatch = *(uint32_t *)(internalStateIn + 0x18);
  *(uint32_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_error = *(uint32_t *)(internalStateIn + 0x1c);
  *(uint8_t *)&((fields::hkbPoseMatchingGenerator *)self)->m_resetCurrentMatchLocalTime_m_bool = *(uint8_t *)(internalStateIn + 0x20);
  return;
}

// @f4 0x1419bda20  Havok/behavior/behavior/generator/posematching/hkbPoseMatchingGeneratorInternalState.h:24
namespace ns_hkbPoseMatchingGeneratorInternalState_operator_new {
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

void hkbPoseMatchingGeneratorInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbPoseMatchingGeneratorInternalState_operator_new
