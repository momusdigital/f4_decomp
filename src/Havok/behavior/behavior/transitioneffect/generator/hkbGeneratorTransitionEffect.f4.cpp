// Functions of Havok/behavior/behavior/transitioneffect/generator/hkbGeneratorTransitionEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x1418d4050
namespace ns_hkbTransitionEffect_scalar_deleting_dtor {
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
class hkbGenerator : public hkReferencedObject {
public:
    virtual ~hkbGenerator();
    uint64_t m_variableBindingSet_m_pntr;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t m_userData;
    uint64_t m_name_m_stringAndFlag;
    uint64_t unk40;
    uint64_t m_nodeInfo;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t m_syncInfo;
    uint64_t unk80;
    uint64_t unk88;
};
class __declspec(novtable) hkbTransitionEffect : public hkbGenerator {
public:
    virtual ~hkbTransitionEffect() {}
    void* hkbTransitionEffect_scalar_deleting_dtor(unsigned flags);   // scalar deleting destructor
    hkRefPtr<hkReferencedObject> m_toGeneratorSelfTransition;   // 90
    uint64_t m_fromGenerator;
    uint64_t m_toGenerator;
};

// unnamed: hkbTransitionEffect scalar deleting destructor
void* hkbTransitionEffect::hkbTransitionEffect_scalar_deleting_dtor(unsigned flags) {
    this->hkbTransitionEffect::~hkbTransitionEffect();
    if (flags & 1)
        hkbTransitionEffect::operator delete(this, sizeof(hkbTransitionEffect));
    return this;
}
}   // namespace ns_hkbTransitionEffect_scalar_deleting_dtor
