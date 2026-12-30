// Functions of Havok/physics/physics/dynamics/world/events/dispatchers/hknpEventMergeAndDispatcher in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141774ca0
namespace ns_hknpEventMergeAndDispatcher_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
class hkMemoryAllocatorBuf : public hkMemoryAllocator {
public:
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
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
    virtual ~hkReferencedObject() {}
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;   // 0a
    uint32_t pad0c;
};
class hkMemoryAllocatorH;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
class hknpEventDispatcher : public hkReferencedObject {
public:
    virtual ~hknpEventDispatcher();
    uint8_t m_data[0x48];
};
struct hknpEventMergeEntry { uint64_t a, b, c, d; };
class __declspec(novtable) hknpEventMergeAndDispatcher : public hknpEventDispatcher {
public:
    hkArray<hknpEventMergeEntry> m_events;   // 58
    static void operator delete(void* p, size_t nbytes) {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, b->m_memSizeAndFlags == 0xffff ? static_cast<int>(nbytes) : b->m_memSizeAndFlags);
    }
    void* hknpEventMergeAndDispatcher_scalar_deleting_dtor(unsigned int flags);   // vector deleting destructor (unnamed)
};

// unnamed vector deleting destructor of hknpEventMergeAndDispatcher (sizeof == 0x68)
void* hknpEventMergeAndDispatcher::hknpEventMergeAndDispatcher_scalar_deleting_dtor(unsigned int flags) {
    this->hknpEventMergeAndDispatcher::~hknpEventMergeAndDispatcher();
    if (flags & 1)
        hknpEventMergeAndDispatcher::operator delete(this, sizeof(hknpEventMergeAndDispatcher));
    return this;
}
}   // namespace ns_hknpEventMergeAndDispatcher_scalar_deleting_dtor
