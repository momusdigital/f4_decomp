// Functions of Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <cstddef>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fcba90  Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifierInternalState.cpp:16
namespace ns_hkbEventsFromRangeModifier_createInternalState {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
class hkbEventsFromRangeModifierInternalState : public hkReferencedObject {
public:
    hkbEventsFromRangeModifierInternalState() {}
    virtual ~hkbEventsFromRangeModifierInternalState();
    hkArray<bool> m_wasActiveInPreviousFrame;   // 10
};
class hkbEventsFromRangeModifier : public hkReferencedObject {
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fcba90
hkReferencedObject* hkbEventsFromRangeModifier::createInternalState() {
    return new hkbEventsFromRangeModifierInternalState();
}
}   // namespace ns_hkbEventsFromRangeModifier_createInternalState

// @f4 0x141fcbaf0  Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifierInternalState.cpp:21
namespace ns_hkbEventsFromRangeModifier_getInternalState {
class hkbEventsFromRangeModifierInternalState : public hkReferencedObject {
public:
    hkArray<hkBool> m_wasActive;
};
class hkbEventsFromRangeModifier : public hkReferencedObject {
public:
    char pad[0x68 - sizeof(hkReferencedObject)];
    hkArray<hkBool> m_wasActive;
    virtual void getInternalState(hkReferencedObject& internalStateOut) const;
};

// src: PC_PDB_2019 0x141fcbaf0
void hkbEventsFromRangeModifier::getInternalState(hkReferencedObject& internalStateOut) const
{
    hkbEventsFromRangeModifierInternalState& state = static_cast<hkbEventsFromRangeModifierInternalState&>(internalStateOut);
    state.m_wasActive = m_wasActive;
}
}   // namespace ns_hkbEventsFromRangeModifier_getInternalState

// @f4 0x141fcbba0  Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifierInternalState.cpp:28
// src: PC_PDB_2019 0x141fcbba0
struct Allocator
{
    struct VTable
    {
        void* slots[3];
        void* (*bufAlloc)(Allocator* self, int& reqNumBytesInOut);   // +0x18
        void (*bufFree)(Allocator* self, void* p, int numBytes);      // +0x20
    };
    VTable* vtbl;
};
extern Allocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc




class hkbEventsFromRangeModifierInternalState : public hkReferencedObject
{
public:
    hkArray<hkBool> m_wasActiveInPreviousFrame; // +0x10
};

class hkbModifier : public hkReferencedObject
{
public:
    char pad10[0x58];
};

class hkbEventsFromRangeModifier : public hkbModifier
{
public:
    virtual void setInternalState(const hkReferencedObject& internalStateIn);
    hkArray<hkBool> m_wasActiveInPreviousFrame; // +0x68
};

void hkbEventsFromRangeModifier::setInternalState(const hkReferencedObject& internalStateIn)
{
    const hkbEventsFromRangeModifierInternalState& internalState = (const hkbEventsFromRangeModifierInternalState&)internalStateIn;
    m_wasActiveInPreviousFrame = internalState.m_wasActiveInPreviousFrame;
}

// @f4 0x141fcbc70  Havok/behavior/behavior/modifier/eventsfromrange/hkbEventsFromRangeModifierInternalState.h:24
namespace ns_hkbEventsFromRangeModifierInternalState_operator_new {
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

void hkbEventsFromRangeModifierInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbEventsFromRangeModifierInternalState_operator_new
