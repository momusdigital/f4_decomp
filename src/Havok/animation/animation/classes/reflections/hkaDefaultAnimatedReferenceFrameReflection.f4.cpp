// Functions of Havok/animation/animation/classes/reflections/hkaDefaultAnimatedReferenceFrameReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e12a40
namespace ns_hkaDefaultAnimatedReferenceFrame_scalar_deleting_dtor {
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
struct hkVector4fS { float v[4]; };
class __declspec(novtable) hkaAnimatedReferenceFrame : public hkReferencedObject {
public:
    virtual ~hkaAnimatedReferenceFrame() {}
    int m_frameType;   // 10
};
class __declspec(novtable) hkaDefaultAnimatedReferenceFrame : public hkaAnimatedReferenceFrame {
public:
    virtual ~hkaDefaultAnimatedReferenceFrame() {}
    void* hkaDefaultAnimatedReferenceFrame_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
    int m_pad14;
    hkVector4fS m_up;        // 20
    hkVector4fS m_forward;   // 30
    float m_duration;        // 40
    int m_pad44;
    hkArray<hkVector4fS> m_referenceFrameSamples;   // 48
    uint64_t m_pad58;
};

// unnamed: hkaDefaultAnimatedReferenceFrame scalar deleting destructor
void* hkaDefaultAnimatedReferenceFrame::hkaDefaultAnimatedReferenceFrame_scalar_deleting_dtor(unsigned flags) {
    this->hkaDefaultAnimatedReferenceFrame::~hkaDefaultAnimatedReferenceFrame();
    if (flags & 1)
        hkaDefaultAnimatedReferenceFrame::operator delete(this, sizeof(hkaDefaultAnimatedReferenceFrame));
    return this;
}
}   // namespace ns_hkaDefaultAnimatedReferenceFrame_scalar_deleting_dtor
