// Functions of Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifierInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <xmmintrin.h>
#include "types/hkbCharacterControllerModifier.h"

// @f4 0x141fc9e00  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifierInternalState.cpp:16
namespace ns_hkbCharacterControllerModifier_createInternalState {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern uint32_t hkMemoryRouter_s_memoryRouter;

struct hkReferencedObject
{
    virtual void unknown000();
};

struct hkbCharacterControllerModifierInternalState : hkReferencedObject
{
    uint32_t m_memSizeAndRefCount;
};


struct hkMemoryAllocator
{
    virtual void unknown000();
    virtual void* blockAlloc(uint32_t size);
};

struct ThreadData
{
    uint8_t unknown000[0x58];
    hkMemoryAllocator* allocator;
};

hkReferencedObject* hkbCharacterControllerModifier_createInternalState(hkbCharacterControllerModifier* object)
{
    ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* memory = threadData->allocator->blockAlloc(0x30);
    if (memory != NULL)
    {
        hkbCharacterControllerModifierInternalState* state = (hkbCharacterControllerModifierInternalState*)memory;
        state->m_memSizeAndRefCount = 0xffff0001;
        new (state) hkbCharacterControllerModifierInternalState;
        return state;
    }
    return NULL;
}
}   // namespace ns_hkbCharacterControllerModifier_createInternalState

// @f4 0x141fc9e50  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifierInternalState.cpp:21
// src: REASONED 0x141fc9e50: copies a 16-byte vector and two flag bytes between two structures

class SourceRecord {
public:
    char m_pad[0x85];
    unsigned char m_byte85;
    char m_gap[0x90 - 0x86];
    __m128 m_vector;
    unsigned char m_byteA0;
};

class DestinationRecord {
public:
    char m_pad[0x10];
    __m128 m_vector;
    unsigned char m_byte20;
    unsigned char m_byte21;
};

void hkbCharacterControllerModifier_getInternalState(SourceRecord const* source, DestinationRecord* destination) {
    destination->m_vector = source->m_vector;
    destination->m_byte20 = source->m_byteA0;
    destination->m_byte21 = source->m_byte85;
}

// @f4 0x141fc9e80  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifierInternalState.cpp:30
// src: PC_PDB_2019 0x141fc9e80
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// A 16-byte aligned block the copy moves in one go.
__declspec(align(16)) struct AlignedBlock
{
    float m_values[4]; // 0x00
};

// The state that is copied in.
struct SourceState
{
    unsigned char unknown_00[0x10]; // 0x00
    AlignedBlock m_block;           // 0x10
    unsigned char m_flagA;          // 0x20
    unsigned char m_flagB;          // 0x21
};

// The state that receives the copy.
class TargetState
{
public:
    void CopyFrom(SourceState const& src);

private:
    unsigned char unknown_00[0x85]; // 0x00
    unsigned char m_flagB;          // 0x85
    unsigned char unknown_86[0x0a]; // 0x86
    AlignedBlock m_block;           // 0x90
    unsigned char m_flagA;          // 0xa0
};

// Copies the block and the two flags out of another state object.
void TargetState::CopyFrom(SourceState const& src)
{
    _mm_store_ps(reinterpret_cast<float*>(&m_block), _mm_load_ps(reinterpret_cast<const float*>(&src.m_block)));
    m_flagA = src.m_flagA;
    m_flagB = src.m_flagB;
}

// @f4 0x141fc9ea0  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifierInternalState.h:26
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
};

extern unsigned char hkbCharacterControllerModifierInternalState_vftable[];

Object* hkbCharacterControllerModifierInternalState_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkbCharacterControllerModifierInternalState_vftable;
    return apArg1;
}

// @f4 0x141fc9ec0  Havok/behavior/behavior/modifier/charactercontroller/hkbCharacterControllerModifierInternalState.h:24
namespace ns_hkbCharacterControllerModifierInternalState_operator_new_2 {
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

void hkbCharacterControllerModifierInternalState_operator_new_2(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbCharacterControllerModifierInternalState_operator_new_2
