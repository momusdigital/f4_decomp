// Functions of Havok/behavior/utilities/classes/reflections/hkbTestIdSelectorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141def640
namespace ns_hkbTestIdSelector_scalar_deleting_dtor {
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
class hkReferencedObject : public hkBaseObject {
public:
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSize == 0xffff ? static_cast<int>(nbytes) : b->m_memSize);
    }
    uint16_t m_referenceCount;   // 08
    uint16_t m_memSize;          // 0a
    uint32_t m_pad0c;
};
class __declspec(novtable) hkbCustomIdSelector : public hkReferencedObject {
public:
    virtual ~hkbCustomIdSelector() {}
};
class __declspec(novtable) hkbTestIdSelector : public hkbCustomIdSelector {
public:
    virtual ~hkbTestIdSelector() {}
    void* hkbTestIdSelector_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
    int m_int;             // 10
    int m_pad14;
    hkStringPtr m_string;  // 18
};

// unnamed: hkbTestIdSelector scalar deleting destructor
void* hkbTestIdSelector::hkbTestIdSelector_scalar_deleting_dtor(unsigned flags) {
    this->hkbTestIdSelector::~hkbTestIdSelector();
    if (flags & 1)
        hkbTestIdSelector::operator delete(this, sizeof(hkbTestIdSelector));
    return this;
}
}   // namespace ns_hkbTestIdSelector_scalar_deleting_dtor
