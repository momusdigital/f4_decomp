// Functions of Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141de3340
namespace ns_hkbEventsFromRangeModifierInternalState_scalar_deleting_dtor {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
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
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    uint64_t unk00;
    uint64_t m_stack_m_impl;
    uint64_t unk10;
    uint64_t m_stack_m_cur;
    uint64_t m_stack_m_end;
    uint64_t m_stack_m_firstNonLifoEnd;
    uint64_t m_stack_m_cachedEmptySlab;
    uint64_t m_stack_m_slabAllocator;
    uint64_t m_stack_m_largeAllocator;
    uint64_t m_stack_m_internalAllocator;
    uint64_t m_temp;
    hkMemoryAllocator* m_heap;   // 58
};
class __declspec(novtable) hkbEventsFromRangeModifierInternalState : public hkReferencedObject {
public:
    virtual ~hkbEventsFromRangeModifierInternalState() {}
    void* hkbEventsFromRangeModifierInternalState_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
    hkArray<bool> m_wasActiveInPreviousFrame;   // 10
};

// unnamed: hkbEventsFromRangeModifierInternalState scalar deleting destructor
void* hkbEventsFromRangeModifierInternalState::hkbEventsFromRangeModifierInternalState_scalar_deleting_dtor(unsigned flags) {
    this->hkbEventsFromRangeModifierInternalState::~hkbEventsFromRangeModifierInternalState();
    if (flags & 1)
        hkbEventsFromRangeModifierInternalState::operator delete(this, sizeof(hkbEventsFromRangeModifierInternalState));
    return this;
}
}   // namespace ns_hkbEventsFromRangeModifierInternalState_scalar_deleting_dtor
