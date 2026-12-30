// Functions of Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGeneratorInternalState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x141fd2710  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGeneratorInternalState.cpp:16
namespace ns_hkbManualSelectorGenerator_createInternalState {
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


struct hkManualSelectorGenerator_InternalState;

struct hkInternalStates
{
    hkManualSelectorGenerator_InternalState* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkInternalStates()
        : m_data(nullptr)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

class hkbManualSelectorGeneratorInternalState : public hkReferencedObject
{
public:
    hkbManualSelectorGeneratorInternalState()
    {
    }

    unsigned char m_padding10_18[0x18 - 0x10];
    hkInternalStates m_internalStates;
};

class hkbManualSelectorGenerator
{
public:
    virtual hkReferencedObject* createInternalState();
};

// src: PC_PDB_2019 0x141fd2710
hkReferencedObject* hkbManualSelectorGenerator::createInternalState()
{
    hkbManualSelectorGeneratorInternalState* state = new hkbManualSelectorGeneratorInternalState();
    return state;
}
}   // namespace ns_hkbManualSelectorGenerator_createInternalState

// @f4 0x141fd2770  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGeneratorInternalState.cpp:21
namespace ns_hkbManualSelectorGenerator_getInternalState {
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

struct hkbManualSelectorGeneratorInternalState {
  char m_head[0x10];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  char m_pad[4];
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbManualSelectorGenerator {
public:
  void getInternalState(hkbManualSelectorGeneratorInternalState &state) const;
  char m_pad[0xb8];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

// src: PC_PDB_2019 0x141fd2770
void hkbManualSelectorGenerator::getInternalState(hkbManualSelectorGeneratorInternalState &internalStateOut) const {
  internalStateOut.m_currentGeneratorIndex = m_currentGeneratorIndex;
  internalStateOut.m_generatorIndexAtActivate = m_generatorIndexAtActivate;
  internalStateOut.m_activeTransitions = m_activeTransitions;
}
}   // namespace ns_hkbManualSelectorGenerator_getInternalState

// @f4 0x141fd2900  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGeneratorInternalState.cpp:30
class hkbStateMachine {
public:
  struct ActiveTransitionInfo {
    ~ActiveTransitionInfo();
    void *m_transitionEffect;
    void *m_transitionEffectInternalStateInfo;
    void *m_transitionInfoReference;
    void *m_transitionInfoReferenceForTE;
    int m_fromStateId;
    int m_toStateId;
  };
};

struct hkbManualSelectorGeneratorInternalState {
  char m_head[0x10];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  char m_pad[4];
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

class hkbManualSelectorGenerator {
public:
  void setInternalState(const hkbManualSelectorGeneratorInternalState &state);
  char m_pad[0xb8];
  short m_currentGeneratorIndex;
  short m_generatorIndexAtActivate;
  hkArray<hkbStateMachine::ActiveTransitionInfo> m_activeTransitions;
};

// src: PC_PDB_2019 0x141fd2900
void hkbManualSelectorGenerator::setInternalState(
    const hkbManualSelectorGeneratorInternalState &state) {
  m_currentGeneratorIndex = state.m_currentGeneratorIndex;
  m_generatorIndexAtActivate = state.m_generatorIndexAtActivate;
  m_activeTransitions = state.m_activeTransitions;
}

// @f4 0x141fd2ab0  Havok/behavior/behavior/generator/manualselector/hkbManualSelectorGeneratorInternalState.h:24
namespace ns_hkbManualSelectorGeneratorInternalState_operator_new {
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

void hkbManualSelectorGeneratorInternalState_operator_new(unsigned long long nbytes)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(nbytes));
}
}   // namespace ns_hkbManualSelectorGeneratorInternalState_operator_new
